//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4

void html_beautify(char *input) {
  char *output = NULL;
  char *line = NULL;
  size_t len = 0;
  size_t i = 0;

  // Step 1: Tokenize the input HTML code
  char *tokens[10];
  tokenize(input, tokens, sizeof(tokens) / sizeof(tokens[0]));

  // Step 2: Remove any unnecessary whitespace
  for (i = 0; i < sizeof(tokens) / sizeof(tokens[0]); i++) {
    line = tokens[i];
    len = strlen(line);
    if (len > 0) {
      if (line[len - 1] == ' ') {
        line[len - 1] = '\0';
      }
    }
  }

  // Step 3: Reconstruct the HTML code with proper indentation
  output = malloc(sizeof(char) * (strlen(input) + 1));
  for (i = 0; i < sizeof(tokens) / sizeof(tokens[0]); i++) {
    line = tokens[i];
    len = strlen(line);
    if (len > 0) {
      if (i == 0) {
        strcpy(output, line);
      } else {
        strcat(output, "\n");
        for (size_t j = 0; j < TAB_SIZE; j++) {
          strcat(output, "    ");
        }
        strcat(output, line);
      }
    }
  }

  // Step 4: Print the beautifully formatted HTML code
  printf("%s\n", output);

  // Free memory
  free(output);
}

// Tokenize a string into an array of tokens
void tokenize(char *str, char **tokens, size_t max_tokens) {
  char *ptr = str;
  size_t len = strlen(str);
  size_t i = 0;

  // Tokenize the string into an array of tokens
  for (i = 0; i < len; i++) {
    if (ptr[i] == '<') {
      // Found a start tag, so check for a closing tag
      size_t j = i + 1;
      while (j < len && ptr[j] != '>') {
        j++;
      }
      if (j < len) {
        // Found the closing tag, so add the token to the array
        tokens[i] = malloc(sizeof(char) * (j - i + 1));
        memcpy(tokens[i], ptr + i, j - i + 1);
        tokens[i][j - i + 1] = '\0';
      }
    } else {
      // Found a text token, so add it to the array
      tokens[i] = malloc(sizeof(char) * (ptr[i] - '!' + 1));
      memcpy(tokens[i], ptr + i, ptr[i] - '!' + 1);
      tokens[i][ptr[i] - '!' + 1] = '\0';
    }
  }
}

int main() {
  char input[] = "<html><body>This is a sample HTML document.</body></html>";
  html_beautify(input);
  return 0;
}