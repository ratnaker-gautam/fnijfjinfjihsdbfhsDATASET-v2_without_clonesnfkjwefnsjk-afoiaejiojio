//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: scientific
// HTML Beautifier v1.0

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4
#define SPACE_SIZE 2

void html_beautify(char* html) {
  int i, j, k, l, tab_count = 0, space_count = 0;
  char* line = html;
  char* token = strtok(html, "<");

  while (token != NULL && token[0] != '\0') {
    if (strcmp(token, "<") == 0) {
      tab_count = 0;
      space_count = 0;
    } else if (strcmp(token, ">") == 0) {
      tab_count = 0;
      space_count = 0;
      continue;
    } else if (strcmp(token, "\t") == 0) {
      tab_count++;
    } else if (strcmp(token, " ") == 0) {
      space_count++;
    } else {
      continue;
    }

    // Check if current line is a valid HTML line
    if (tab_count > TAB_SIZE || space_count > SPACE_SIZE) {
      // If line is too long, wrap it to the next line
      if (tab_count > TAB_SIZE) {
        printf("Wrapping line: %s\n", line);
        tab_count = 0;
        space_count = 0;
        line = strtok(NULL, "<");
      } else if (space_count > SPACE_SIZE) {
        printf("Wrapping line: %s\n", line);
        space_count = 0;
        line = strtok(NULL, "<");
      }
    }

    // Add the current token to the output
    printf("%s", token);

    // Advance to the next token
    token = strtok(NULL, "<");
  }
}

int main() {
  char html[] = "<html><body><p>This is a sample HTML document.</p><p>This is another sample HTML document.</p></body></html>";

  html_beautify(html);

  return 0;
}