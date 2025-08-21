//Gemma-7B DATASET v1.0 Category: Firewall ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main() {
  char input;
  int state = 0;
  char output = ' ';

  while (1) {
    input = getchar();
    switch (state) {
      case 0:
        if (input == 'a') {
          state = 1;
          output = 'b';
        } else if (input == 'b') {
          state = 2;
          output = 'c';
        } else if (input == 'c') {
          state = 0;
          output = ' ';
        }
        break;
      case 1:
        if (input == 'a') {
          state = 1;
          output = 'b';
        } else if (input == 'b') {
          state = 2;
          output = 'c';
        } else if (input == 'c') {
          state = 0;
          output = ' ';
        }
        break;
      case 2:
        if (input == 'a') {
          state = 1;
          output = 'b';
        } else if (input == 'b') {
          state = 2;
          output = 'c';
        } else if (input == 'c') {
          state = 0;
          output = ' ';
        }
        break;
    }
    printf("%c", output);
  }
}