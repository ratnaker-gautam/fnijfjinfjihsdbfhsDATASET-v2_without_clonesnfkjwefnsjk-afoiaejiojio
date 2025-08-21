//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

int main() {
  char* str = "int main() { return 0; }";
  char* ptr = str;
  int state = 0;
  int brackets = 0;
  while (*ptr) {
    switch (state) {
      case 0:
        if (*ptr == 'i') {
          state = 1;
          brackets++;
        } else if (*ptr == '{' && brackets == 0) {
          state = 2;
          brackets++;
        } else if (*ptr == ')') {
          state = 3;
          brackets--;
        } else if (*ptr == '}') {
          state = 4;
          brackets--;
        } else {
          state = 0;
        }
        break;
      case 1:
        if (*ptr == 'n') {
          state = 2;
          brackets++;
        } else {
          state = 0;
        }
        break;
      case 2:
        if (*ptr == '}') {
          state = 3;
          brackets--;
        } else {
          state = 0;
        }
        break;
      case 3:
        if (*ptr == ')') {
          state = 4;
          brackets--;
        } else {
          state = 0;
        }
        break;
      case 4:
        if (*ptr == ';') {
          state = 0;
        } else {
          state = 0;
        }
        break;
    }
    ptr++;
  }
  return 0;
}