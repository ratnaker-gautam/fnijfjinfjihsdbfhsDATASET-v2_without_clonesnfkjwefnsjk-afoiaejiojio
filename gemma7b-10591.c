//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

void text_to_ascii(char text[]) {
  int i = 0;
  while (text[i] != '\0') {
    switch (text[i]) {
      case 'a':
        printf("%c ", 97);
        break;
      case 'b':
        printf("%c ", 98);
        break;
      case 'c':
        printf("%c ", 99);
        break;
      case 'd':
        printf("%c ", 100);
        break;
      case 'e':
        printf("%c ", 101);
        break;
      case 'f':
        printf("%c ", 102);
        break;
      case 'g':
        printf("%c ", 103);
        break;
      case 'h':
        printf("%c ", 104);
        break;
      case 'i':
        printf("%c ", 105);
        break;
      case 'j':
        printf("%c ", 106);
        break;
      case 'k':
        printf("%c ", 107);
        break;
      case 'l':
        printf("%c ", 108);
        break;
      case 'm':
        printf("%c ", 109);
        break;
      case 'n':
        printf("%c ", 110);
        break;
      case 'o':
        printf("%c ", 111);
        break;
      case 'p':
        printf("%c ", 112);
        break;
      case 'q':
        printf("%c ", 113);
        break;
      case 'r':
        printf("%c ", 114);
        break;
      case 's':
        printf("%c ", 115);
        break;
      case 't':
        printf("%c ", 116);
        break;
      case 'u':
        printf("%c ", 117);
        break;
      case 'v':
        printf("%c ", 118);
        break;
      case 'w':
        printf("%c ", 119);
        break;
      case 'x':
        printf("%c ", 120);
        break;
      case 'y':
        printf("%c ", 121);
        break;
      case 'z':
        printf("%c ", 122);
        break;
      default:
        printf("%c ", 32);
    }
    i++;
  }
}

int main() {
  char text[] = "This is a text that will be converted to ASCII art.";
  text_to_ascii(text);
  printf("\n");
  return 0;
}