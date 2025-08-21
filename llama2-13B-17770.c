//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *output = malloc(strlen(input) * 2 + 1);
  char *line = output;
  char *token;
  char *prev_token = NULL;
  int indent = 0;

  // Tokenize the input string
  while ((token = strtok(input, " \t\n")) != NULL) {
    if (prev_token == NULL) {
      // First token, start of a new line
      *line = '\n';
      line++;
      indent = 0;
    }

    // Increment the indent level for each subsequent token
    if (indent < MAX_INDENT) {
      indent++;
    }

    // Check for empty tokens and remove them
    if (token[0] == '\0') {
      continue;
    }

    // Add the token to the output string
    strcpy(line, token);
    line += strlen(token);

    // Check for closing tags and remove them
    if (token[0] == '</' && token[1] == 'p') {
      *line = '\n';
      line++;
      indent--;
    }

    // Set the previous token to the current token
    prev_token = token;
  }

  // Add the last line of the input string to the output string
  strcpy(line, input);
  line += strlen(input);

  // Remove any remaining whitespace at the end of the output string
  while (isspace(line[strlen(output) - 1])) {
    line[strlen(output) - 1] = '\0';
  }

  // Print the beautified HTML
  printf("%s\n", output);

  free(output);
}

int main() {
  char input[] = "<p>This is a sample HTML document.</p><p>This is another sample HTML document.</p>";
  html_beautify(input);
  return 0;
}