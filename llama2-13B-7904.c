//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024
#define INDENT_LEN 4

void html_beautify(char *input) {
  char *output = NULL;
  char *current = input;
  char *next = NULL;
  char *indent = NULL;
  int level = 0;
  int i = 0;

  // Create a new string to hold the beautified HTML
  output = malloc(strlen(input) * 2);

  // Iterate through the input string, leveling up and down as needed
  while (*current != '\0') {
    // Check for opening tags
    if ((next = strstr(current, "<")) != NULL) {
      // Level up
      level++;
      indent = malloc(INDENT_LEN * (level + 1));
      memset(indent, ' ', INDENT_LEN * (level + 1));
      strncpy(indent, "  ", INDENT_LEN * (level + 1));
      current = next + 1;
    }

    // Check for closing tags
    if ((next = strstr(current, "</")) != NULL) {
      // Level down
      level--;
      current = next + 1;
    }

    // Add the current character to the output string
    if (level == 0) {
      output = strncat(output, current, 1);
    } else {
      output = strncat(output, indent, INDENT_LEN * (level + 1));
      output = strncat(output, current, 1);
    }
  }

  // Add the final newline
  output = strncat(output, "\n", 1);

  // Print the beautified HTML
  printf("%s", output);

  // Free memory
  free(output);
  free(indent);
}

int main() {
  char input[] = "<html><body>Hello <b>world</b>!</body></html>";
  html_beautify(input);
  return 0;
}