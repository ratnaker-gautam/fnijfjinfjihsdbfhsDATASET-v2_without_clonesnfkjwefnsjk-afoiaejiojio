//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html) {
  char *p = html;
  char *q = NULL;
  int indent = 0;

  while (*p) {
    if (q && *q == '}' && *p == '{' && indent > 0) {
      for (int i = 0; i < indent; i++) {
        printf(" ");
      }
    }

    switch (*p) {
      case '<':
        printf("<");
        q = p;
        indent++;
        break;
      case '(':
        printf("(");
        q = p;
        indent++;
        break;
      case ')':
        printf(")");
        q = p;
        indent--;
        break;
      case '}':
        printf("}");
        q = p;
        indent--;
        break;
      default:
        printf("%c", *p);
    }

    p++;
  }

  printf("\n");
}

int main() {
  char *html = "<!DOCTYPE html>\n<html>\n<head>\n\t<title>My Page</title>\n</head>\n<body>\n\t<h1>My Heading</h1>\n\t<p>My paragraph.</p>\n</body>\n</html>";

  beautify_html(html);

  return 0;
}