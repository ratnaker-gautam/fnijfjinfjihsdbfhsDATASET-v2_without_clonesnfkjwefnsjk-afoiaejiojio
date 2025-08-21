//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Rusty old survivor's toolkit for user input sanitization
#define MAX_INPUT_LEN 1024

void strip_non_ascii(char* input) {
  int i = 0;
  while (input[i]) {
    if (input[i] < 32 || input[i] > 126) {
      input[i] = ' ';
    }
    i++;
  }
}

void strip_control_chars(char* input) {
  int i = 0;
  while (input[i]) {
    if (input[i] < 32) {
      input[i] = ' ';
    }
    i++;
  }
}

void strip_whitespace(char* input) {
  int i = 0, j = 0;
  while (input[i]) {
    if (input[i] != ' ') {
      input[j++] = input[i];
    }
    i++;
  }
  input[j] = '\0';
}

int main() {
  // Geiger counter clicks and whirls as we cautiously step into the irradiated wasteland of user input...
  char input[MAX_INPUT_LEN];

  printf("Wastelander, what be yer input, hmm?\n");
  fgets(input, MAX_INPUT_LEN, stdin);

  // Scan for contaminated characters...
  strip_non_ascii(input);
  strip_control_chars(input);
  strip_whitespace(input);

  // Hope for the best, but prepare for the worst...
  if (strlen(input) == 0) {
    printf("Yer input be as empty as the ghoul's lair, wasteland.\n");
    return 1;
  }

  printf("Input sanitized, ready for further scavenging.");

  return 0;
}