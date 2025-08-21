//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define MAX_INDENT 4

void html_beautify(char* input) {
  char* output = malloc(strlen(input) * 2);
  int i, j, k, l;
  char* line = output;
  char* prev_line = NULL;

  // remove leading and trailing spaces
  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] == ' ' && prev_line[strlen(prev_line) - 1] != ' ') {
      prev_line[strlen(prev_line) - 1] = '\0';
    }
  }

  // replace multiple spaces with one space
  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] == ' ') {
      for (j = 1; j < 4; j++) {
        if (input[i + j] == ' ') {
          input[i + j] = ' ';
        }
      }
    }
  }

  // add line breaks and indentation
  for (i = 0; input[i] != '\0'; i++) {
    if (input[i] == '<') {
      // find closing >
      for (j = i + 1; input[j] != '>'; j++) {
        if (input[j] == '>') {
          break;
        }
      }
      // add line breaks before and after closing >
      for (k = i; k < j; k++) {
        if (input[k] == '\n') {
          continue;
        }
        output[k - i] = '\n';
      }
      output[j - i] = '\n';
      i = j + 1;
    }
  }

  // remove trailing spaces
  for (i = strlen(output) - 1; i >= 0; i--) {
    if (output[i] == ' ') {
      output[i] = '\0';
    }
  }

  printf("%s\n", output);
}

int main() {
  char input[] = "<html><body><p>This is a paragraph of text.</p><p>This is another paragraph of text.</p></body></html>";
  html_beautify(input);
  return 0;
}