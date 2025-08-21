//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct MorseCode {
  char character;
  char *code;
};

struct MorseCode morseCodes[] = {
  { 'A', ".-" },
  { 'B', "-..." },
  { 'C', "-.-." },
  { 'D', "-.." },
  { 'E', "." },
  { 'F', "..-." },
  { 'G', "--." },
  { 'H', "...." },
  { 'I', ".." },
  { 'J', ".---" },
  { 'K', "-.-" },
  { 'L', ".-.." },
  { 'M', "--" },
  { 'N', "-." },
  { 'O', "---" },
  { 'P', ".--." },
  { 'Q', "--.-" },
  { 'R', ".-." },
  { 'S', "..." },
  { 'T', "-" },
  { 'U', "..-"},
  { 'V', "...-" },
  { 'W', ".--" },
  { 'X', "-..-"},
  { 'Y', "-.--" },
  { 'Z', "--.." },
  { '0', "-----" },
  { '1', ".----" },
  { '2', "..---" },
  { '3', "...--" },
  { '4', "....-" },
  { '5', "....." },
  { '6', "-...." },
  { '7', "--..." },
  { '8', "---.." },
  { '9', "----." },
  { ' ', "    " }
};

int main(void) {
  char text[1024];
  char morseCode[1024];

  printf("Enter text to convert to Morse code: ");
  fgets(text, sizeof(text), stdin);

  int i, j;
  for (i = 0; i < strlen(text); i++) {
    for (j = 0; j < sizeof(morseCodes) / sizeof(struct MorseCode); j++) {
      if (text[i] == morseCodes[j].character) {
        strcat(morseCode, morseCodes[j].code);
        strcat(morseCode, " ");
        break;
      }
    }
  }

  printf("Morse Code: %s\n", morseCode);

  return 0;
}