//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void beautify_html(char *html_code) {
  int i, j, k, indent = 0, in_comment = 0, previous_state = 0;

  for (i = 0; html_code[i] != '\0'; i++) {
    switch (html_code[i]) {
      case '(':
      case '{':
      case '[':
        indent++;
        break;
      case ')':
      case '}':
      case ']':
        indent--;
        break;
      case '/':
      case '"':
      case '/*':
        in_comment = 1;
        break;
      case '*/':
        in_comment = 0;
        break;
      case '\n':
        if (previous_state == 1) {
          for (j = 0; j < indent; j++) {
            html_code[i - j] = ' ';
          }
        }
        previous_state = 1;
        break;
    }
  }

  return;
}

int main() {
  char html_code[] = "<p><b>Hello, world!</b></p>\n"
    "<div>This is a div element with <strong>nested tags</strong>.</div>\n"
    "<pre>This is a preformatted code block.</pre>";

  beautify_html(html_code);

  printf("%s", html_code);

  return 0;
}