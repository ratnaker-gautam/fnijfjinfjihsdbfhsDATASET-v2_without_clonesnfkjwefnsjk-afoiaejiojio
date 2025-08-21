//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int i = 0;

  // Get the source code from the user
  printf("Enter the source code: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Remove the newline character from the end of the buffer
  buffer[strcspn(buffer, "\n")] = '\0';

  // Beautify the code
  beautify(buffer);

  // Print the beautified code
  printf("The beautified code is:\n\n");
  printf("%s", buffer);

  return 0;
}

void beautify(char *buffer) {
  int i = 0;
  int indent = 0;
  char *line = buffer;

  // Iterate over the lines of the code
  for (; line[i] != '\0'; i++) {
    // Check if the line starts with a comment or a keyword
    if (line[i] == '/' || (line[i] >= 'a' && line[i] <= 'z')) {
      // Increase the indent
      indent++;
    } else {
      // Decrease the indent
      indent--;
    }

    // Indent the line
    for (int j = 0; j < indent; j++) {
      buffer[i - j] = ' ';
    }

    // Print the line
    printf("%s", line);
  }
}