//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 256

int main()
{
  char text[MAX_BUFFER_SIZE];
  char morseCode[MAX_BUFFER_SIZE][4] = {
    {'.---', '-..---', '-..', '.'},
    {'.---', '..---', '-..', '.'},
    {'.---', '...---', '....', '.'},
    {'.---', '....---', '.....', '.'},
    {'-..', '-.--', '---', '.'},
    {'.---', '--..---', '---.', '.'},
    {'-..', '---..', '---', '.'},
    {'.---', '--.--', '---', '.'}
  };

  printf("Enter text: ");
  fgets(text, MAX_BUFFER_SIZE, stdin);

  for (int i = 0; text[i] != '\0'; i++)
  {
    switch (text[i])
    {
      case 'a':
      case 'A':
        printf("%s ", morseCode[0]);
        break;
      case 'b':
      case 'B':
        printf("%s ", morseCode[1]);
        break;
      case 'c':
      case 'C':
        printf("%s ", morseCode[2]);
        break;
      case 'd':
      case 'D':
        printf("%s ", morseCode[3]);
        break;
      case 'e':
      case 'E':
        printf("%s ", morseCode[4]);
        break;
      case 'f':
      case 'F':
        printf("%s ", morseCode[5]);
        break;
      case 'g':
      case 'G':
        printf("%s ", morseCode[6]);
        break;
      case 'h':
      case 'H':
        printf("%s ", morseCode[7]);
        break;
    }
  }

  printf("\n");

  return 0;
}