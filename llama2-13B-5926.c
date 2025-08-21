//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to beautify HTML code
void html_beautify(char *input) {
  // 1. Remove unnecessary tags
  char *ptr = strtok(input, "<");
  while (ptr != NULL && ptr[0] != '\0') {
    if (ptr[1] == '/') {
      // Remove self-closing tag
      if (ptr[2] == '>') {
        input[strcspn(input, ptr)] = '\0';
      } else {
        // Remove opening tag
        input[strcspn(input, ptr) + 2] = '\0';
      }
    } else {
      // Keep opening tag
      input[strcspn(input, ptr) + 1] = '\0';
    }
    ptr = strtok(NULL, "<");
  }

  // 2. Add proper indentation
  int indent = 0;
  for (int i = 0; i < strlen(input); i++) {
    if (input[i] == '<') {
      indent++;
    } else if (input[i] == '>') {
      indent--;
    }
    if (indent > 0) {
      input[i] = '\t';
    }
  }

  // 3. Format HTML code
  char *output = malloc(strlen(input) * 2);
  for (int i = 0; i < strlen(input); i++) {
    if (input[i] == '<') {
      output[i] = '<';
    } else if (input[i] == '>') {
      output[i] = '>';
    } else {
      output[i] = input[i];
    }
  }

  printf("%s\n", output);
  free(output);
}

int main() {
  char input[] = "<html><body><p>This is a messy HTML code.</p><b>This is a bold text.</b></body></html>";
  html_beautify(input);
  return 0;
}