//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_WIDTH 4
#define MAX_LINE_LENGTH 100

void html_beautify(char *input) {
  char *output = malloc(strlen(input) * 2);
  char *line = output;
  char *current = input;
  char *last_space = NULL;
  int line_length = 0;

  while (*current != '\0') {
    if (*current == '<') {
      last_space = strchr(current, ' ');
      if (last_space != NULL) {
        *last_space = '\0';
      }
      current++;
      line_length = 0;
      continue;
    }

    if (line_length >= MAX_LINE_LENGTH - TAB_WIDTH) {
      *line++ = '\n';
      line_length = 0;
    }

    *line++ = *current;
    line_length++;

    if (*current == '>' && last_space != NULL) {
      *last_space = '>';
    }

    current++;
  }

  *line++ = '\n';
  *line = '\0';

  printf("%s\n", output);

  free(output);
}

int main() {
  char input[] = "<html><body><p>This is a paragraph of text</p><p>With<b>bold</b>words</p></body></html>";
  html_beautify(input);
  return 0;
}