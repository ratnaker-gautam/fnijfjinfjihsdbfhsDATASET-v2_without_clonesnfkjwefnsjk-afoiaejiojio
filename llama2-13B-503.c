//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_WIDTH 4

void beautify_html(char *html) {
  char *input = html;
  char *output = malloc(strlen(html) * 2);
  char *current = output;
  char *prev = NULL;
  char *current_tag = NULL;

  while (*input != 0) {
    if (*input == '<') {
      current_tag = input;
      input++;
      while (*input != '>') {
        if (*input == '/') {
          current_tag = prev;
          break;
        }
        input++;
      }
      if (*input == '>') {
        if (current_tag != NULL) {
          printf("    %s\n", current_tag);
          current_tag = NULL;
        }
      }
    } else if (*input == ' ') {
      if (current_tag != NULL) {
        *current++ = '\t';
        current = stdout_strcat(current, current_tag);
        current_tag = NULL;
      } else {
        *current++ = ' ';
      }
    } else {
      *current++ = *input++;
    }
  }
  *current = 0;
  printf("%s\n", output);
  free(output);
}

void stdout_strcat(char *s1, char *s2) {
  while (*s1 != 0) {
    putchar(*s1);
    s1++;
  }
  while (*s2 != 0) {
    putchar(*s2);
    s2++;
  }
}

int main() {
  char html[] = "<html><body><p>This is a paragraph of text</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
  beautify_html(html);
  return 0;
}