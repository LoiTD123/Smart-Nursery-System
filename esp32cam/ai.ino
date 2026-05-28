#include "model.h"
#include <TensorFlowLite_ESP32.h>
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"

uint8_t *tensor_arena;

tflite::MicroInterpreter* interpreter;
TfLiteTensor* input;
TfLiteTensor* output;

tflite::MicroErrorReporter error_reporter;

void initModel() {

  tensor_arena = (uint8_t*) malloc(ARENA_SIZE);

  if (!tensor_arena) {
    Serial.println("Arena malloc failed");
    while (1);
  }

  const tflite::Model* model = tflite::GetModel(model_48_int8_tflite);

  static tflite::MicroMutableOpResolver<6> resolver;
  resolver.AddConv2D();
  resolver.AddMaxPool2D();
  resolver.AddFullyConnected();
  resolver.AddLogistic();
  resolver.AddQuantize();
  resolver.AddDequantize();

  static tflite::MicroInterpreter static_interpreter(
    model, resolver, tensor_arena, ARENA_SIZE, &error_reporter
  );

  interpreter = &static_interpreter;
  interpreter->AllocateTensors();

  input = interpreter->input(0);
  output = interpreter->output(0);
}

int runInference(uint8_t* img) {

  memcpy(input->data.uint8, img, 48 * 48 * 3);

  if (interpreter->Invoke() == kTfLiteOk) {

    int score = output->data.uint8[0];

    Serial.print("SCORE: ");
    Serial.println(score);

    return (score > 105) ? 1 : 0;
  }

  Serial.println("INFERENCE FAIL");
  return 0;
}