//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: thoughtful
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int index = 0;

  // Simulate some text input
  buffer[index++] = 'H';
  buffer[index++] = 'a';
  buffer[index++] = 'r';
  buffer[index++] = 'o';
  buffer[index++] = '\n';
  buffer[index++] = 'W';
  buffer[index++] = 'o';
  buffer[index++] = 'r';
  buffer[index++] = 'ld';
  buffer[index++] = '\n';

  // Beautify the text
  beautify_text(buffer);

  // Print the beautified text
  printf("%s", buffer);

  return 0;
}

void beautify_text(char *buffer) {
  int i = 0;
  int line_number = 1;
  char previous_character = '\0';

  // Iterate over the text
  for (i = 0; buffer[i] != '\0'; i++) {
    // Indent the first character of each line
    if (buffer[i] == '\n') {
      line_number++;
      indents_lines(buffer, i, line_number);
    }

    // Handle special characters
    switch (buffer[i]) {
      case '.':
      case ',':
      case '?':
      case '!':
        previous_character = buffer[i];
    }

    // Format the text according to the previous character
    if (previous_character != '\0' && buffer[i] != '\n') {
      buffer[i] = ' ';
    }
  }
}

void indents_lines(char *buffer, int index, int line_number) {
  int i = index;
  for (i = index; buffer[i] != '\n' && buffer[i] != '\0'; i++) {
    buffer[i] = ' ';
  }
  buffer[i] = '\n';
}