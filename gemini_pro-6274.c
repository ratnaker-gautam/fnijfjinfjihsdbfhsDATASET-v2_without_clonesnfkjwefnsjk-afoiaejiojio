//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct morse_code {
  char letter;
  char *code;
};

struct morse_code morse_codes[] = {
  {'A', ".-"},
  {'B', "-..."},
  {'C', "-.-."},
  {'D', "-.."},
  {'E', "."},
  {'F', "..-."},
  {'G', "--."},
  {'H', "...."},
  {'I', ".."},
  {'J', ".---"},
  {'K', "-.-"},
  {'L', ".-.."},
  {'M', "--"},
  {'N', "-."},
  {'O', "---"},
  {'P', ".--."},
  {'Q', "--.-"},
  {'R', ".-."},
  {'S', "..."},
  {'T', "-"},
  {'U', "..-"},
  {'V', "...-"},
  {'W', ".--"},
  {'X', "-..-"},
  {'Y', "-.--"},
  {'Z', "--.."},
  {'0', "-----"},
  {'1', ".----"},
  {'2', "..---"},
  {'3', "...--"},
  {'4', "....-"},
  {'5', "....."},
  {'6', "-...."},
  {'7', "--..."},
  {'8', "---.."},
  {'9', "----."},
  {' ', " "}
};

char *to_morse_code(char letter) {
  for (int i = 0; i < sizeof(morse_codes) / sizeof(struct morse_code); i++) {
    if (morse_codes[i].letter == letter) {
      return morse_codes[i].code;
    }
  }
  return NULL;
}

char *to_english(char *morse_code) {
  for (int i = 0; i < sizeof(morse_codes) / sizeof(struct morse_code); i++) {
    if (strcmp(morse_codes[i].code, morse_code) == 0) {
      return &morse_codes[i].letter;
    }
  }
  return NULL;
}

int main() {
  char text[] = "HELLO WORLD";
  char *morse_code = to_morse_code(text);
  printf("%s\n", morse_code);
  char *english = to_english(morse_code);
  printf("%s\n", english);
  return 0;
}