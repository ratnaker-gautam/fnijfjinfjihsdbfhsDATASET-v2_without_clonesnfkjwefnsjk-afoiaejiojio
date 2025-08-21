//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

void beautify_html(char *html) {
  int i, j, k;
  char *p, *tmp;
  int in_tag = 0;
  int in_attribute = 0;
  int in_comment = 0;
  int in_doctype = 0;
  int in_script = 0;
  int in_style = 0;
  int indent_level = 0;
  int indent_size = 2;
  char indent[MAX_LINE_LENGTH];

  memset(indent, ' ', sizeof(indent));

  for (i = 0; html[i] != '\0'; i++) {
    if (in_comment) {
      if (html[i] == '*' && html[i + 1] == '/') {
        in_comment = 0;
        i++;
        continue;
      }
      continue;
    }
    if (in_doctype) {
      if (html[i] == '>') {
        in_doctype = 0;
        continue;
      }
      continue;
    }
    if (in_script) {
      if (html[i] == '<' && html[i + 1] == '/') {
        in_script = 0;
        continue;
      }
      continue;
    }
    if (in_style) {
      if (html[i] == '<' && html[i + 1] == '/') {
        in_style = 0;
        continue;
      }
      continue;
    }
    if (in_tag) {
      if (html[i] == '>') {
        in_tag = 0;
        continue;
      }
      if (html[i] == ' ') {
        continue;
      }
      if (html[i] == '=') {
        in_attribute = 1;
        continue;
      }
      if (in_attribute) {
        if (html[i] == '"' || html[i] == '\'') {
          in_attribute = 0;
          continue;
        }
        continue;
      }
      continue;
    }
    if (html[i] == '<') {
      if (html[i + 1] == '!') {
        if (html[i + 2] == '-' && html[i + 3] == '-') {
          in_comment = 1;
          i += 3;
          continue;
        }
        if (html[i + 2] == 'D' && html[i + 3] == 'O' && html[i + 4] == 'C' && html[i + 5] == 'T' && html[i + 6] == 'Y' && html[i + 7] == 'P' && html[i + 8] == 'E') {
          in_doctype = 1;
          i += 8;
          continue;
        }
      }
      if (html[i + 1] == 's' && html[i + 2] == 'c' && html[i + 3] == 'r' && html[i + 4] == 'i' && html[i + 5] == 'p' && html[i + 6] == 't') {
        in_script = 1;
        i += 6;
        continue;
      }
      if (html[i + 1] == 's' && html[i + 2] == 't' && html[i + 3] == 'y' && html[i + 4] == 'l' && html[i + 5] == 'e') {
        in_style = 1;
        i += 5;
        continue;
      }
      in_tag = 1;
      continue;
    }
    if (html[i] == '\n') {
      printf("\n%s", indent);
      indent_level = 0;
      continue;
    }
    if (html[i] == ' ') {
      if (indent_level == 0) {
        continue;
      }
      printf(" ");
      continue;
    }
    printf("%c", html[i]);
    indent_level++;
  }
}

int main() {
  char html[] = "<html><head><title>Example</title></head><body><h1>Hello, world!</h1></body></html>";
  beautify_html(html);
  return 0;
}