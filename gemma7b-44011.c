//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: light-weight
#include <stdio.h>
#include <string.h>

void beautify_html(char *html) {
  char *p = html;
  char *s = NULL;
  int indent = 0;

  while (*p) {
    switch (*p) {
      case '<':
        s = strchr(p, '>');
        if (s) {
          int len = s - p;
          char *nl = strchr(p, '\n');
          if (nl) {
            int lines = (nl - p) / len;
            for (int i = 0; i < lines; i++) {
              for (int j = 0; j < indent; j++) {
                printf(" ");
              }
              printf("<%s>\n", p);
            }
            indent++;
          } else {
            printf("<%s>\n", p);
            indent++;
          }
        } else {
          printf("<%s>\n", p);
          indent++;
        }
        break;
      case ' ':
        if (indent) {
          printf(" ");
        }
        break;
      default:
        printf("%c", *p);
        break;
    }
    p++;
  }

  printf("\n");
}

int main() {
  char html[] = "<p><b>Hello, world!</b></p>\n"
                   "<div>This is a div.</div>";

  beautify_html(html);

  return 0;
}