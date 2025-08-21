//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>

void draw_ascii_art(char *text) {
  int text_length = strlen(text);
  int i, j;

  for (i = 0; i < text_length; i++) {
    switch (text[i]) {
      case 'a':
      case 'A':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'b':
      case 'B':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'c':
      case 'C':
        printf("|\n|\n");
        break;
      case 'd':
      case 'D':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'e':
      case 'E':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'f':
      case 'F':
        printf("|\n|\n");
        break;
      case 'g':
      case 'G':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'h':
      case 'H':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'i':
      case 'I':
        printf("|\n|\n");
        break;
      case 'j':
      case 'J':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'k':
      case 'K':
        printf("|\n|\n");
        break;
      case 'l':
      case 'L':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'm':
      case 'M':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'n':
      case 'N':
        printf("|\n|\n");
        break;
      case 'o':
      case 'O':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'p':
      case 'P':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'q':
      case 'Q':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'r':
      case 'R':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 's':
      case 'S':
        printf("|\n|\n");
        break;
      case 't':
      case 'T':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'u':
      case 'U':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'v':
      case 'V':
        printf("|\n|\n");
        break;
      case 'w':
      case 'W':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'x':
      case 'X':
        printf("|\n|\n");
        break;
      case 'y':
      case 'Y':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      case 'z':
      case 'Z':
        for (j = 0; j < 5; j++) {
          printf("|\n");
        }
        break;
      default:
        printf("Unknown character.\n");
    }
  }

  printf("\n");
}

int main() {
  char text[200];

  printf("Enter text: ");
  fgets(text, 200, stdin);

  draw_ascii_art(text);

  return 0;
}