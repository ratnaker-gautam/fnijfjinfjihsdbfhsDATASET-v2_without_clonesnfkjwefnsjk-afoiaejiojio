//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char* html) {
  char* line = html;
  char* prev_line = NULL;
  int indent = 0;
  int line_length = 0;

  while (*line != '\0') {
    if (*line == '<') {
      line_length = 0;
      prev_line = line;
      while (*line != '>') {
        if (*line == ' ' || *line == '\t') {
          line_length++;
        }
        line++;
      }
      if (line_length > MAX_LINE_LENGTH) {
        line_length = MAX_LINE_LENGTH;
        prev_line = line;
      }
      line += strcspn(line, ">");
      if (*line == '>') {
        line++;
      }
    } else if (*line == '>') {
      if (prev_line != NULL) {
        if (strlen(prev_line) > MAX_LINE_LENGTH) {
          printf("Line too long (%d > %d)\n", strlen(prev_line), MAX_LINE_LENGTH);
          html_beautify(prev_line);
          prev_line = NULL;
        }
      }
    } else {
      line_length++;
      if (line_length > MAX_LINE_LENGTH) {
        line_length = MAX_LINE_LENGTH;
        prev_line = line;
      }
    }
  }
}

int main() {
  char* html = "<html><body><p>This is a<br>very long sentence</p><p>That should be wrapped</p></body></html>";
  html_beautify(html);
  printf("%s\n", html);
  return 0;
}