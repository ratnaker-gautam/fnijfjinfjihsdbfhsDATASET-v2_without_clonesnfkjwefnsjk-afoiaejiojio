//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>

void text_to_ascii(char *text) {
  int text_length = strlen(text);
  int i, j;

  for (i = 0; i < text_length; i++) {
    switch (text[i]) {
      case 'a':
      case 'A':
        for (j = 0; j < 5; j++) {
          printf("%c ", 218);
        }
        printf("\n");
        break;
      case 'b':
      case 'B':
        for (j = 0; j < 5; j++) {
          printf("%c ", 219);
        }
        printf("\n");
        break;
      case 'c':
      case 'C':
        for (j = 0; j < 5; j++) {
          printf("%c ", 220);
        }
        printf("\n");
        break;
      case 'd':
      case 'D':
        for (j = 0; j < 5; j++) {
          printf("%c ", 221);
        }
        printf("\n");
        break;
      case 'e':
      case 'E':
        for (j = 0; j < 5; j++) {
          printf("%c ", 222);
        }
        printf("\n");
        break;
      default:
        printf("%c ", text[i] - 65 + 218);
    }
  }

  printf("\n");
}

int main() {
  char text[] = "HELLO WORLD!";

  text_to_ascii(text);

  return 0;
}