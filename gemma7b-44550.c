//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: future-proof
#include <stdio.h>
#include <string.h>

int main() {
  char str[] = "HELLO WORLD!";
  char morse_code[256] = {
    '.---', '-..---', '.---.', '-..-.', '---.',
    '.---', '-..', '---', '.--.', '--..-'
  };
  int i = 0;

  for (i = 0; str[i] != '\0'; i++) {
    switch (str[i]) {
      case 'a':
        printf("%s ", morse_code[0]);
        break;
      case 'b':
        printf("%s ", morse_code[1]);
        break;
      case 'c':
        printf("%s ", morse_code[2]);
        break;
      case 'd':
        printf("%s ", morse_code[3]);
        break;
      case 'e':
        printf("%s ", morse_code[4]);
        break;
      case 'f':
        printf("%s ", morse_code[5]);
        break;
      case 'g':
        printf("%s ", morse_code[6]);
        break;
      case 'h':
        printf("%s ", morse_code[7]);
        break;
      case 'i':
        printf("%s ", morse_code[8]);
        break;
      case 'j':
        printf("%s ", morse_code[9]);
        break;
      case 'k':
        printf("%s ", morse_code[10]);
        break;
      case 'l':
        printf("%s ", morse_code[11]);
        break;
      case 'm':
        printf("%s ", morse_code[12]);
        break;
      case 'n':
        printf("%s ", morse_code[13]);
        break;
      case 'o':
        printf("%s ", morse_code[14]);
        break;
      case 'p':
        printf("%s ", morse_code[15]);
        break;
      case 'q':
        printf("%s ", morse_code[16]);
        break;
      case 'r':
        printf("%s ", morse_code[17]);
        break;
      case 's':
        printf("%s ", morse_code[18]);
        break;
      case 't':
        printf("%s ", morse_code[19]);
        break;
      case 'u':
        printf("%s ", morse_code[20]);
        break;
      case 'v':
        printf("%s ", morse_code[21]);
        break;
      case 'w':
        printf("%s ", morse_code[22]);
        break;
      case 'x':
        printf("%s ", morse_code[23]);
        break;
      case 'y':
        printf("%s ", morse_code[24]);
        break;
      case 'z':
        printf("%s ", morse_code[25]);
        break;
      default:
        printf("Invalid character\n");
    }
    printf(" ");
  }

  printf("\n");

  return 0;
}