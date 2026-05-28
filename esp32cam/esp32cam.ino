#include "config.h"
#include "esp_camera.h"

void initCamera();
void connectWiFi();
void initModel();
void resize48(uint8_t*, uint8_t*);
int runInference(uint8_t*);
void push(int);
int stable();
int sendClass(int);


void setup() {
  Serial.begin(115200);

  initCamera();
  connectWiFi();
  initModel();

  Serial.println("START");
}

void loop() {

  camera_fb_t* fb = esp_camera_fb_get();

  if (!fb) {
    Serial.println("Camera FAIL");
    delay(100);
    return;
  }

  static uint8_t img[48 * 48 * 3];
  resize48(fb->buf, img);

  int cls = runInference(img);

  Serial.print("RAW CLS: ");
  Serial.println(cls);

  push(cls);
  int final_cls = stable();

  Serial.print("STABLE CLS: ");
  Serial.println(final_cls);

  static int last = -1;

  if (final_cls != last) {

    Serial.print("TRY SEND: ");
    Serial.println(final_cls);

    int code = sendClass(final_cls);

    Serial.print("HTTP CODE: ");
    Serial.println(code);

    if (code > 0) {
      last = final_cls;
      Serial.println("SEND OK");
    } else {
      Serial.println("SEND FAIL");
    }
  }

  esp_camera_fb_return(fb);

  delay(1200);
}