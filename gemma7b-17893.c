//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void beautify(char **str) {
  char *p = *str;
  char prev = '\0';
  int indent = 0;
  int line_start = -1;

  while (*p) {
    switch (*p) {
      case '(':
      case '{':
      case '[':
        line_start = p - *str;
        indent++;
        break;
      case ')':
      case '}':
      case ']':
        if (line_start != -1) {
          int num_spaces = indent - 1;
          for (int i = line_start; i < p - *str; i++) {
            printf("%*c ", num_spaces, ' ');
          }
          printf("%c\n", *p);
          line_start = -1;
          indent--;
        }
        break;
      default:
        if (prev == '\n') {
          indent++;
        }
        printf("%c ", *p);
    }

    prev = *p;
    p++;
  }

  printf("\n");
}

int main() {
  char *str = "{\n  int a = 1;\n  if (a == 1) {\n    printf(\"Hello, world!\");\n  }\n}";

  beautify(&str);

  printf("%s", str);

  return 0;
}