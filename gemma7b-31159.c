//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MODULE_SIZE 5
#define MAX_MODULES 20

typedef struct Module {
  int x, y;
  int state;
} Module;

Module modules[MAX_MODULES];

void generateQRcode(char *data) {
  int dataLen = strlen(data);
  int modulesUsed = 0;

  for (int i = 0; i < dataLen; i++) {
    switch (data[i]) {
      case '0':
        modules[modulesUsed].state = 0;
        break;
      case '1':
        modules[modulesUsed].state = 1;
        break;
      case '2':
        modules[modulesUsed].state = 2;
        break;
      case '3':
        modules[modulesUsed].state = 3;
        break;
    }
    modulesUsed++;
  }

  // Create the QR code matrix
  for (int y = 0; y < MODULE_SIZE; y++) {
    for (int x = 0; x < MODULE_SIZE; x++) {
      int moduleState = modules[x].state & modules[y].state;
      switch (moduleState) {
        case 0:
          printf(" ");
          break;
        case 1:
          printf("o");
          break;
        case 2:
          printf("x");
          break;
        case 3:
          printf("O");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  char data[] = "Hello, world!";
  generateQRcode(data);

  return 0;
}