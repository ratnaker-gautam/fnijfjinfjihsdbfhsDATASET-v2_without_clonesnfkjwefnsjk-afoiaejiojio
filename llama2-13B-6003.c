//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void html_beautify(char *input) {
  char *output = malloc(strlen(input) * 2);
  char *current_line = output;
  char *last_line = NULL;
  char *indent = "";
  int line_count = 1;

  // Tokenize the input HTML code into individual lines
  char *tokens[1024];
  int token_count = 0;
  char *token = strtok(input, "\n");
  while (token != NULL) {
    tokens[token_count++] = token;
    token = strtok(NULL, "\n");
  }

  // Beautify the HTML code
  for (int i = 0; i < token_count; i++) {
    // Check if the current line is a empty line
    if (strlen(tokens[i]) == 0) {
      // Add a newline character to the output
      *current_line++ = '\n';
      continue;
    }

    // Check if the current line is a block-level element
    if (strstr(tokens[i], "<") != NULL) {
      // Add an indent to the current line
      strcat(current_line, indent);

      // Check if the current line is a self-closing element
      if (strstr(tokens[i], "/>") != NULL) {
        // Add a newline character to the output
        *current_line++ = '\n';
      } else {
        // Add a closing tag to the output
        *current_line++ = '>';
        last_line = current_line;
      }

      // Add the current line to the output
      strcat(output, tokens[i]);
      current_line++;

      // Check if the current line is the last line of the element
      if (strstr(tokens[i], "</") != NULL) {
        // Add a closing tag to the output
        *current_line++ = '>';
        last_line = current_line;
      }

      // Check if the current line is a block-level element
    } else {
      // Add the current line to the output
      strcat(output, tokens[i]);
      current_line++;
    }

    // Check if the current line is the last line of the file
    if (strcmp(tokens[i], "\n") == 0) {
      // Add a newline character to the output
      *current_line++ = '\n';
    }
  }

  // Remove any remaining whitespace from the output
  char *ptr = output;
  while (*ptr != '\0') {
    if (*ptr == ' ' || *ptr == '\t') {
      ptr++;
    } else {
      break;
    }
  }
  output = ptr;

  // Print the beautified HTML code
  printf("%s", output);

  // Free the memory used by the tokens
  for (int i = 0; i < token_count; i++) {
    free(tokens[i]);
  }
  free(tokens);
}

int main() {
  char input[] = "<html><body><p>Hello, world!</p><p>This is a <b>bold</b> sentence.</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
  html_beautify(input);
  return 0;
}