//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char str[] = "HELLO WORLD";
  int i = 0;
  char c;
  char morse[20] = {'.---', '-..---', '-..', '---.', '.---.', '--..', '---', '.---', '.-..', '--.', '---..', '.---', '..-.', '...-', '---', '.---', '....', '..---', '.-..-'};

  for (i = 0; str[i] != '\0'; i++) {
    c = str[i];
    switch (c) {
      case 'a':
        printf(morse[0]);
        break;
      case 'b':
        printf(morse[1]);
        break;
      case 'c':
        printf(morse[2]);
        break;
      case 'd':
        printf(morse[3]);
        break;
      case 'e':
        printf(morse[4]);
        break;
      case 'f':
        printf(morse[5]);
        break;
      case 'g':
        printf(morse[6]);
        break;
      case 'h':
        printf(morse[7]);
        break;
      case 'i':
        printf(morse[8]);
        break;
      case 'j':
        printf(morse[9]);
        break;
      case 'k':
        printf(morse[10]);
        break;
      case 'l':
        printf(morse[11]);
        break;
      case 'm':
        printf(morse[12]);
        break;
      case 'n':
        printf(morse[13]);
        break;
      case 'o':
        printf(morse[14]);
        break;
      case 'p':
        printf(morse[15]);
        break;
      case 'q':
        printf(morse[16]);
        break;
      case 'r':
        printf(morse[17]);
        break;
      case 's':
        printf(morse[18]);
        break;
      case 't':
        printf(morse[19]);
        break;
      case 'u':
        printf(morse[20]);
        break;
      case 'v':
        printf(morse[21]);
        break;
      case 'w':
        printf(morse[22]);
        break;
      case 'x':
        printf(morse[23]);
        break;
      case 'y':
        printf(morse[24]);
        break;
      case 'z':
        printf(morse[25]);
        break;
    }
    printf(" ");
  }

  printf("\n");

  return 0;
}