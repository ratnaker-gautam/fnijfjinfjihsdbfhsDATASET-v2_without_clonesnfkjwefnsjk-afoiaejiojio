//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 4096
#define INDENT_SIZE 4

void html_beautify(char *html) {
  char *temp;
  int len = strlen(html);
  int i, j;

  // Step 1: Remove unnecessary whitespaces
  temp = html;
  while (isspace(*temp)) {
    temp++;
  }
  html = temp;

  // Step 2: Indent the code
  for (i = 0; i < len; i++) {
    if (html[i] == '<') {
      j = 0;
      while (isspace(html[i + j])) {
        j++;
      }
      html[i] = ' ';
      for (int k = 0; k < j; k++) {
        html[i + k] = ' ';
      }
      i++;
    }
  }

  // Step 3: Recursively format the HTML elements
  for (i = 0; i < len; i++) {
    if (html[i] == '<') {
      html_beautify(html + i);
      i += strlen(html + i);
    }
  }

  // Step 4: Remove unnecessary line breaks
  temp = html;
  while (*temp) {
    if (*temp == '\n') {
      temp++;
      continue;
    }
    break;
  }
  html = temp;

  // Step 5: Add spaces between elements
  for (i = 0; i < len; i++) {
    if (html[i] == '<') {
      j = 0;
      while (isspace(html[i + j])) {
        j++;
      }
      html[i] = ' ';
      for (int k = 0; k < j; k++) {
        html[i + k] = ' ';
      }
      i++;
    }
  }
}

int main() {
  char html[] = "<html><body><p>This is a sample text</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
  html_beautify(html);
  printf("%s\n", html);
  return 0;
}