//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html) {
  char *p = html;
  char *q = NULL;
  int indent = 0;

  while (*p) {
    switch (*p) {
      case '<':
        q = strchr(p, '>');
        if (q) {
          int num_spaces = q - p;
          for (int i = 0; i < num_spaces; i++) {
            printf(" ");
          }
          printf("<");
          p = q + 1;
          indent++;
        } else {
          printf("<");
          p++;
          indent++;
        }
        break;
      case '>':
        q = strchr(p, '<');
        if (q) {
          int num_spaces = q - p;
          for (int i = 0; i < num_spaces; i++) {
            printf(" ");
          }
          printf(">");
          p = q + 1;
          indent--;
        } else {
          printf(">");
          p++;
          indent--;
        }
        break;
      default:
        if (indent > 0) {
          for (int i = 0; i < indent; i++) {
            printf(" ");
          }
        }
        printf("%c", *p);
        p++;
    }
  }

  printf("\n");
}

int main() {
  char *html = "<p>This is a <b>bold</b> sentence.</p>\n";
  beautify_html(html);

  return 0;
}