//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *output = malloc(strlen(input) * 2);
  char *token, *current_tag = NULL, *previous_tag = NULL;
  int i, j, level = 0;

  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] == '<') {
      token = strtok(&input[i + 1], ">");
      if (strcmp(token, "/") == 0) {
        if (current_tag != NULL) {
          level--;
          if (level == 0) {
            current_tag = NULL;
          }
        }
      } else {
        current_tag = token;
        level++;
      }
    } else if (input[i] == '>') {
      if (current_tag != NULL) {
        strcat(output, "\n");
        for (j = 0; j < level; j++) {
          strcat(output, "    ");
        }
        strcat(output, current_tag);
        current_tag = NULL;
      }
    } else {
      if (current_tag != NULL) {
        strcat(output, " ");
      }
      strcat(output, input[i]);
    }
  }
  if (current_tag != NULL) {
    strcat(output, "\n");
    for (j = 0; j < level; j++) {
      strcat(output, "    ");
    }
    strcat(output, current_tag);
  }
  printf("%s\n", output);
  free(output);
}

int main() {
  char input[] = "<html><body><p>This is a paragraph of text.</p><ul><li>This is a list item.</li></ul></body></html>";
  html_beautify(input);
  return 0;
}