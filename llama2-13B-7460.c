//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Safe integer square root function
int sqrt_safe(int x) {
  if (x <= 0) return 0;
  int y = (int)sqrt(x);
  if (y * y > x) y--;
  return y;
}

// Safe sine function
float sin_safe(float x) {
  if (x == 0) return 0;
  float y = sin(x);
  if (y > 1) y = 1;
  if (y < -1) y = -1;
  return y;
}

// Safe cosine function
float cos_safe(float x) {
  if (x == 0) return 1;
  float y = cos(x);
  if (y > 1) y = 1;
  if (y < -1) y = -1;
  return y;
}

// Safe tangent function
float tan_safe(float x) {
  if (x == 0) return 0;
  float y = tan(x);
  if (y > 1) y = 1;
  if (y < -1) y = -1;
  return y;
}

int main() {
  srand(time(NULL));
  int n = 10; // number of random inputs to test
  int i;
  for (i = 0; i < n; i++) {
    int x = rand() % 100; // random input
    printf("%d: sqrt_safe(x) = %d\n", i, sqrt_safe(x));
    printf("%.2f: sin_safe(x) = %.2f\n", x, sin_safe(x));
    printf("%.2f: cos_safe(x) = %.2f\n", x, cos_safe(x));
    printf("%.2f: tan_safe(x) = %.2f\n", x, tan_safe(x));
  }
  return 0;
}