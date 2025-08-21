//LLAMA2-13B DATASET v1.0 Category: Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159
#define EULER_MACGRATH 0.57721566490153286060651209

int main() {
  double x, y, z, w;
  char str[100];
  int i, j, k, l;

  // Gaussian Elimination
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      for (k = 0; k < 10; k++) {
        for (l = 0; l < 10; l++) {
          if (i * j * k * l == 0) {
            continue;
          }
          x = i * j * k * l;
          y = i * j * l * k;
          z = i * k * j * l;
          w = i * k * l * j;
          sprintf(str, "%.2f %%.2f %%.2f %%.2f", x, y, z, w);
          printf("%s\n", str);
        }
      }
    }
  }

  // Euler-Mascheroni Constant
  for (i = 2; i < 100; i++) {
    w = 1;
    for (j = 2; j < i; j++) {
      w *= (i - j) / (j * (i - j - 1) / 2);
    }
    printf("%d %d %d\n", i, w, EULER_MACGRATH);
  }

  // Pi
  for (i = 2; i < 100; i++) {
    x = 1;
    y = 0;
    for (j = 2; j < i; j++) {
      x *= (i - j) / (j * (i - j - 1) / 2);
      y += x * (j * (i - j - 1) / 2);
    }
    printf("%d %f\n", i, y / (2 * x));
  }

  return 0;
}