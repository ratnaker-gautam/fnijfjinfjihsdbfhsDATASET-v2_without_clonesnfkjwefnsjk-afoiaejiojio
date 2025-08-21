//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: mind-bending
#include <stdio.h>
#include <string.h>

int main() {
  char text[] = "This is a C text to be converted to Morse code.";
  int i = 0;

  for (i = 0; text[i] != '\0'; i++) {
    switch (text[i]) {
      case 'a':
        MorseCode('.---');
        break;
      case 'b':
        MorseCode('-....');
        break;
      case 'c':
        MorseCode('-..');
        break;
      case 'd':
        MorseCode('.---');
        break;
      case 'e':
        MorseCode('.-');
        break;
      case 'f':
        MorseCode('..-.');
        break;
      case 'g':
        MorseCode('--.');
        break;
      case 'h':
        MorseCode('....');
        break;
      case 'i':
        MorseCode('-..-.');
        break;
      case 'j':
        MorseCode('.---');
        break;
      case 'k':
        MorseCode('-.--');
        break;
      case 'l':
        MorseCode('..---');
        break;
      case 'm':
        MorseCode('--');
        break;
      case 'n':
        MorseCode('-.');
        break;
      case 'o':
        MorseCode('---');
        break;
      case 'p':
        MorseCode('.--.');
        break;
      case 'q':
        MorseCode('--..');
        break;
      case 'r':
        MorseCode('.-.');
        break;
      case 's':
        MorseCode('...');
        break;
      case 't':
        MorseCode('-');
        break;
      case 'u':
        MorseCode('..-');
        break;
      case 'v':
        MorseCode('...-');
        break;
      case 'w':
        MorseCode('.--');
        break;
      case 'x':
        MorseCode('-..');
        break;
      case 'y':
        MorseCode('..-..');
        break;
      case 'z':
        MorseCode('---..');
        break;
      case ' ':
        MorseCode('/');
        break;
      default:
        printf("Error: Invalid character.");
        break;
    }
  }

  return 0;
}

void MorseCode(char code[]) {
  printf("%s", code);
  printf("\n");
}