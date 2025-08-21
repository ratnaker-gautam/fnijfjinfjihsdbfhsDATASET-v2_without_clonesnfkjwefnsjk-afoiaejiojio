//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Romeo's love for Juliet
#define MY_LOVE "JULIET"

// Juliet's love for Romeo
#define HER_LOVE "ROMEO"

// Morse code conversion table
char *morse_table[] = {
    ".-", "..-", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--",
    "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",
    "..--", "-....", "--...", "---..", "----", ".-.-.-", "--..--", "..--..", "...---", "....--",
    "....-.", ".....", "-....-", "--...-", "---...", "----.", "-----",
};

// Function to convert a character to Morse code
char *char_to_morse(char c) {
  if (c >= 'A' && c <= 'Z') {
    c += 32;
  }
  return morse_table[c - 'a'];
}

// Function to convert a string to Morse code
char *string_to_morse(char *str) {
  char *morse_str = malloc(strlen(str) * 5);
  int i;
  for (i = 0; str[i] != '\0'; i++) {
    strcat(morse_str, char_to_morse(str[i]));
  }
  return morse_str;
}

// Romeo sends a message to Juliet
char *romeo_message(char *str) {
  char *morse_str = string_to_morse(str);
  return morse_str;
}

// Juliet responds to Romeo
char *juliet_response(char *morse_str) {
  char *str = malloc(strlen(morse_str) / 5);
  int i, j, k;
  for (i = 0, j = 0; morse_str[i] != '\0'; i++) {
    for (k = 0; k < 26; k++) {
      if (strcmp(morse_str + i, morse_table[k]) == 0) {
        str[j++] = k + 'a';
        i += strlen(morse_table[k]) - 1;
        break;
      }
    }
  }
  return str;
}

// Two lovers meet
int main() {
  // Romeo's message
  char *romeo_msg = romeo_message(MY_LOVE);
  printf("Romeo: %s\n", romeo_msg);

  // Juliet's response
  char *juliet_res = juliet_response(romeo_msg);
  printf("Juliet: %s\n", juliet_res);

  return 0;
}