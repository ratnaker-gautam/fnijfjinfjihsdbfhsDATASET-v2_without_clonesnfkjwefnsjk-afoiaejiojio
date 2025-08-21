//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *output = malloc(strlen(input) * 2);
  char *current = output;
  char *prev = NULL;
  char *last_tag = NULL;
  int level = 0;

  // Tokenize the input HTML
  while (*input != '\0') {
    if (isspace(*input)) {
      // Ignore whitespace
    } else if (*input == '<') {
      // Start of tag
      level++;
      last_tag = current;
      current++;
    } else if (*input == '>') {
      // End of tag
      level--;
      current++;
    } else {
      // Handle non-whitespace, non-tag characters
      if (prev == NULL) {
        *current = *input;
      } else {
        *current = *prev;
      }
      prev = current;
    }
  }

  // Beautify the HTML
  while (level > 0) {
    // Increase indent for current tag
    for (int i = 0; i < level; i++) {
      *current++ = ' ';
    }

    // Check if the current tag is self-closing
    if (last_tag != NULL && last_tag[1] == '/') {
      // Self-closing tag, so remove the />
      *last_tag = '\0';
    }

    // Close the current tag
    *current++ = '>';

    // Decrease the level
    level--;
  }

  // Add a final newline
  *current++ = '\n';

  // Output the beautified HTML
  printf("%s\n", output);

  // Free memory
  free(output);
}

int main() {
  char input[] = "<html><body><p>This is a <b>beautiful</b> paragraph.</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
  html_beautify(input);
  return 0;
}