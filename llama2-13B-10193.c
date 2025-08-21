//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LEN 1024
#define MAX_INDENT 4

void html_beautify(char* html) {
  char* line = html;
  char* curr_line = html;
  char* prev_line = NULL;
  char* next_line = NULL;
  int indent = 0;
  int state = 0;

  while (*line != '\0') {
    if (state == 0) {
      if (*line == '<') {
        state = 1;
        prev_line = curr_line;
        curr_line++;
      } else if (*line == '>') {
        state = 2;
        next_line = curr_line;
        curr_line++;
      } else if (*line == ' ') {
        indent++;
      } else {
        *curr_line = *line;
      }
    } else if (state == 1) {
      if (*line == ' ' || *line == '\t') {
        indent++;
      } else if (*line == '>') {
        state = 2;
        next_line = curr_line;
        curr_line++;
      } else {
        *curr_line = *line;
      }
    } else if (state == 2) {
      if (*line == ' ' || *line == '\t') {
        indent++;
      } else if (*line == '/') {
        state = 3;
        next_line = curr_line;
        curr_line++;
      } else {
        *curr_line = *line;
      }
    } else if (state == 3) {
      if (*line == '>') {
        state = 4;
        next_line = curr_line;
        curr_line++;
      } else {
        *curr_line = *line;
      }
    } else {
      *curr_line = *line;
    }
    line++;
  }

  // clean up
  html[strcspn(html, "\n")] = '\0';

  // print the beautified HTML
  printf("%s\n", html);
}

int main() {
  char html[] = "<html><body><p>This is a <b>sample</b> sentence.</p><p>This is another <i>sample</i> sentence.</p></body></html>";

  html_beautify(html);

  return 0;
}