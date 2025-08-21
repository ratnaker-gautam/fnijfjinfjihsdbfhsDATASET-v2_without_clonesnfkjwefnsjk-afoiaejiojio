//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *line, *output = malloc(strlen(input) * 2);
  int i, j, indent = 0;

  // Iterate over each line of the input HTML
  for (line = strtok(input, "\n"); line != NULL; line = strtok(NULL, "\n")) {
    // Check if the line is a tag or a text
    if (strncmp(line, "<", 1) == 0) {
      // Tag found, count the indentation
      for (i = 0; line[i] != '>'; i++) {
        if (line[i] == ' ') {
          indent++;
        } else {
          break;
        }
      }

      // Add the indentation to the output
      for (j = 0; j < indent; j++) {
        output[j] = ' ';
      }
      output[j] = '<';
      j++;

      // Copy the rest of the line to the output
      strcpy(output + j, line + 1);
      break;
    } else {
      // Text line, just copy it to the output
      strcpy(output, line);
      output[strcspn(output, "\n")] = '\0';
    }
  }

  // Replace multiple consecutive whitespace with a single space
  for (i = 0; i < strlen(output); i++) {
    if (output[i] == ' ') {
      if (i < strlen(output) - 1 && output[i + 1] == ' ') {
        output[i] = ' ';
      }
    }
  }

  // Remove trailing whitespace
  for (i = strlen(output) - 1; i >= 0; i--) {
    if (output[i] == ' ') {
      output[i] = '\0';
    }
  }

  // Print the beautified HTML
  printf("%s\n", output);

  free(output);
}

int main() {
  char input[] = "<html><body>Hello, world!</body></html>";
  html_beautify(input);
  return 0;
}