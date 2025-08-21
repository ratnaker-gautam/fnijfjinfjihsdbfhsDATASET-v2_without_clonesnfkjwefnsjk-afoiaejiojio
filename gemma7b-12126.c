//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generate_qr_code(char* data) {
  int i, j, k, l, size = 25;
  int matrix[size][size];
  char* p = data;

  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      matrix[i][j] = 0;
    }
  }

  l = 0;
  while (*p) {
    switch (*p) {
      case 'A':
        matrix[l/size][l%size] = 1;
        break;
      case 'B':
        matrix[l/size][l%size] = 2;
        break;
      case 'C':
        matrix[l/size][l%size] = 3;
        break;
      case 'D':
        matrix[l/size][l%size] = 4;
        break;
      case 'E':
        matrix[l/size][l%size] = 5;
        break;
      default:
        break;
    }
    p++;
    l++;
  }

  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

int main() {
  char data[] = "Hello, world!";
  generate_qr_code(data);

  return 0;
}