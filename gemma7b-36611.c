//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main() {
  system("rm -rf *.bmp");
  system("mkdir qr");
  system("touch qr/qr.bmp");

  char* data = "Hello, world!";
  int w = 256;
  int h = 256;
  int module_size = 3;

  QR_code_generator(w, h, module_size, data);

  system("convert qr/qr.bmp -scale 2 qr/qr.bmp");
  system("mv qr/qr.bmp ./");

  return 0;
}

void QR_code_generator(int w, int h, int module_size, char* data) {
  int d = strlen(data) + 1;
  int n = w * h;

  int** matrix = (int**)malloc(n * sizeof(int*));
  for (int i = 0; i < n; i++) {
    matrix[i] = (int*)malloc(n * sizeof(int));
  }

  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      matrix[y][x] = 0;
    }
  }

  int i = 0;
  while (data[i] != '\0') {
    int module_number = data[i] / module_size;
    matrix[module_number][module_number] = 1;
    i++;
  }

  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      if (matrix[y][x] == 1) {
        fprintf(stderr, "Set pixel at (%d, %d)\n", x, y);
      }
    }
  }

  free(matrix);
}