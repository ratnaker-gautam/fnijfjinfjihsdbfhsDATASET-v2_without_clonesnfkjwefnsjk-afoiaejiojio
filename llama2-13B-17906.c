//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char *input) {
  int i, j, k;
  char line[MAX_LINE_LENGTH];
  char *token;
  char *indent = "";
  int indent_level = 0;
  char *output = malloc(strlen(input) * 2);

  // Tokenize the input HTML
  token = strtok(input, "<");
  while (token != NULL) {
    if (strcmp(token, "<") == 0) {
      // Handle opening tags
      if (indent_level == 0) {
        indent_level++;
        indent = "    ";
      }
      strcpy(line, indent);
      strcat(line, token);
      token = strtok(NULL, ">");
      if (token == NULL) {
        break;
      }
      strcat(line, token);
      output[i++] = '\n';
      output[i++] = '\n';
    } else {
      // Handle closing tags
      if (strcmp(token, "/>") == 0) {
        break;
      }
      strcpy(line, indent);
      strcat(line, token);
      output[i++] = '\n';
    }
  }

  // Output the beautified HTML
  for (i = 0; i < strlen(output); i++) {
    if (output[i] == '\n') {
      output[i] = '\r';
    }
  }
  printf("%s", output);

  free(output);
}

int main() {
  char input[] = "<html><body><p>This is a sample HTML document.</p></body></html>";
  html_beautify(input);
  return 0;
}