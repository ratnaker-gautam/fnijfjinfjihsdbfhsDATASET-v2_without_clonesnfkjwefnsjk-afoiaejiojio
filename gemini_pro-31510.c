//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code lookup table
const char* morse_codes[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
  "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
  "..-", "...-", ".--", "-..-", "-.--", "--..", "-.--.-", ".-.-.-", "--..--",
  ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..",
  "----.", "-----", "|",  ".----.", "-....-", "--..--", "---...", "----.",
  "-----.", "...---...", "...-..-", "...--..", "....-.."
};

// Convert a character to Morse code
char* to_morse_code(char c) {
  if (c >= 'a' && c <= 'z') {
    c -= 32;
  }
  int index = c - 'A';
  return strdup(morse_codes[index]);
}

// Convert a string to Morse code
char* to_morse_code_string(char* str) {
  char* morse_code = malloc(strlen(str) * 5);
  int i;
  for (i = 0; i < strlen(str); i++) {
    strcat(morse_code, to_morse_code(str[i]));
    strcat(morse_code, " ");
  }
  return morse_code;
}

// Print a string in Morse code
void print_morse_code(char* morse_code) {
  int i;
  for (i = 0; i < strlen(morse_code); i++) {
    if (morse_code[i] == '.') {
      printf("·");
    } else if (morse_code[i] == '-') {
      printf("-");
    } else if (morse_code[i] == ' ') {
      printf(" ");
    }
  }
  printf("\n");
}

int main() {
  char* str = "HELLO WORLD";
  char* morse_code = to_morse_code_string(str);
  printf("Original string: %s\n", str);
  printf("Morse code: %s\n", morse_code);
  print_morse_code(morse_code);
  free(morse_code);
  return 0;
}