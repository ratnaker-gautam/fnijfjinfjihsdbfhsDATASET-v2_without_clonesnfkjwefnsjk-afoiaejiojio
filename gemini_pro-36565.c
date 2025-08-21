//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: futuristic
// **Nebula: A Cosmic Text Processing Odyssey**

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Nebula Text
char *nebula_text = "Immerse yourself in the ethereal realm of text with Nebula, an advanced text processing conduit that transcends the boundaries of the mundane.";

// Text Manipulation Functions
void transpose(char *text);
void reverse_every_nth_word(char *text, int n);
void swap_alternate_characters(char *text);

int main() {
  // Welcome Message
  printf("\n**Welcome to Nebula: The Cosmic Text Processor**\n");

  // Display Original Text
  printf("\nOriginal Text:\n%s\n", nebula_text);

  // Initiate Cosmic Transformations
  transpose(nebula_text);
  reverse_every_nth_word(nebula_text, 3);
  swap_alternate_characters(nebula_text);

  // Display Transformed Text
  printf("\nTransformed Text:\n%s\n", nebula_text);

  return 0;
}

// Transpose Text
void transpose(char *text) {
  int len = strlen(text);
  char temp[len];

  for (int i = 0; i < len; i++) {
    temp[i] = text[len - i - 1];
  }

  strcpy(text, temp);
}

// Reverse Every Nth Word
void reverse_every_nth_word(char *text, int n) {
  int len = strlen(text), count = 0;
  char *start_word = text, *end_word;

  while (text[count] != '\0') {
    if (text[count] == ' ') {
      if (count % n == 0) {
        end_word = &text[count - 1];
        while (start_word < end_word) {
          char temp = *start_word;
          *start_word++ = *end_word;
          *end_word-- = temp;
        }
      }

      start_word = &text[count + 1];
    }
    count++;
  }
}

// Swap Alternate Characters
void swap_alternate_characters(char *text) {
  int len = strlen(text);

  for (int i = 0; i < len - 1; i += 2) {
    char temp = text[i];
    text[i] = text[i + 1];
    text[i + 1] = temp;
  }
}