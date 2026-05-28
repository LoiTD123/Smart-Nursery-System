#define BUF 3
int hist[BUF] = {0};
int idx = 0;

void push(int v) {
  hist[idx++] = v;
  if (idx >= BUF) idx = 0;
}

int stable() {
  int sum = 0;
  for (int i = 0; i < BUF; i++) sum += hist[i];
  return (sum >= 2) ? 1 : 0;
}