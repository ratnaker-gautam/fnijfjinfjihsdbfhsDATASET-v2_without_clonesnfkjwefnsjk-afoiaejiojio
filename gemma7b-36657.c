//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char **html) {
  char *p = *html;
  char *q = NULL;
  int indent = 0;
  int state = 0;

  while (*p) {
    switch (state) {
      case 0:
        if (*p == '<') {
          state = 1;
          q = p;
        } else if (*p == '>') {
          state = 0;
          printf("%*s", indent, "");
          printf("<%s>\n", p - q);
        } else {
          printf("%c", *p);
        }
        break;
      case 1:
        if (*p == ' ') {
          state = 2;
          q = p;
        } else if (*p == '>' && q) {
          state = 0;
          printf("%*s", indent, "");
          printf("<%s>\n", q - p);
          indent++;
        } else {
          printf("%c", *p);
        }
        break;
      case 2:
        if (*p == ' ') {
          state = 0;
          printf("%*s", indent, "");
          printf("<%s>\n", q - p);
          indent--;
        } else {
          printf("%c", *p);
        }
        break;
    }
    p++;
  }
  printf("\n");
}

int main() {
  char *html = "<div><b>Hello, world!</b></div>";
  beautify_html(&html);
  return 0;
}