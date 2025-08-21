//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 256

void generateQrCode(char *data) {
  int i, j, k, l, n, d;
  int matrix[MAX][MAX];
  char code[MAX];

  n = strlen(data);
  l = n / 10;
  d = n % 10;
  for (i = 0; i < l; i++) {
    code[i] = data[i] - '0' + 48;
  }
  code[l] = data[l] - '0' + 48;
  code[l + 1] = d + 48;

  for (i = 0; i < MAX; i++) {
    for (j = 0; j < MAX; j++) {
      matrix[i][j] = 0;
    }
  }

  for (i = 0; i < l; i++) {
    for (j = 0; j < l; j++) {
      if (code[i] == code[j]) {
        matrix[i][j] = 1;
      }
    }
  }

  for (i = 0; i < MAX; i++) {
    for (j = 0; j < MAX; j++) {
      if (matrix[i][j] == 1) {
        printf("%c ", 248);
      } else {
        printf("%c ", 255);
      }
    }
    printf("\n");
  }
}

int main() {
  char data[] = "1234";
  generateQrCode(data);

  return 0;
}