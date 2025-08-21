//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *line, *ptr, *next;
  int indent = 0;
  int line_length = 0;

  // Loop through each line of the input HTML
  for (line = input; *line != '\0'; line++) {
    // Check if the current line is a tag
    if (*line == '<') {
      // Find the end of the tag
      ptr = strchr(line, '>');
      if (ptr != NULL) {
        // Check if the tag has a closing slash
        if (*(ptr + 1) == '/') {
          // Remove the closing slash
          *(ptr + 1) = '\0';
        }
        // Indent the line
        for (int i = 0; i < indent; i++) {
          printf("    ");
        }
        printf("%s\n", line);
        indent += MAX_INDENT;
      } else {
        // Check if the tag is a self-closing tag
        if (strstr(line, "/>") != NULL) {
          // Remove the self-closing tag
          *line = '\0';
        }
        // Indent the line
        for (int i = 0; i < indent; i++) {
          printf("    ");
        }
        printf("%s\n", line);
        indent += MAX_INDENT;
      }
    } else {
      // Check if the current line is a text line
      if (*line == ' ') {
        // Check if the line is a empty line
        if (line[1] == '\0') {
          // Remove the empty line
          continue;
        }
        // Check if the line is too long
        if (line_length > MAX_LINE_LENGTH) {
          // Wrap the line
          for (int i = 0; i < MAX_LINE_LENGTH - line_length; i++) {
            printf("    ");
          }
          printf("%s\n", line);
          line_length = 0;
        } else {
          // Add the line to the output
          line_length += strlen(line);
          printf("%s\n", line);
        }
      }
    }
  }
}

int main() {
  char input[] = "<html><body><p>This is a paragraph of text.</p><p>This is another paragraph of text.</p></body></html>";
  html_beautify(input);
  return 0;
}