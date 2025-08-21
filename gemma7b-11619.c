//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: futuristic
#include <stdio.h>
#include <string.h>

void beautify_html(char *html) {
  int i, j, k, l, indent = 0;
  char temp[1024], tag[256], closing_tag[256];

  for (i = 0; html[i] != '\0'; i++) {
    tag[0] = '\0';
    closing_tag[0] = '\0';

    for (j = i; html[j] != '\0' && html[j] != '<'; j++) {
      tag[j - i] = html[j];
    }

    for (k = i; html[k] != '\0' && html[k] != '>'; k++) {
      closing_tag[k - i] = html[k];
    }

    l = strlen(tag);

    if (l > 0) {
      for (k = 0; k < l; k++) {
        if (tag[k] == ' ' && closing_tag[k] == ' ') {
          indent++;
        } else if (tag[k] != ' ' && closing_tag[k] != ' ') {
          indent = 0;
        }
      }

      for (k = 0; k < l; k++) {
        if (tag[k] == ' ' && closing_tag[k] == ' ') {
          html[k] = ' ';
        } else if (tag[k] != ' ' && closing_tag[k] != ' ') {
          html[k] = ' ';
          for (j = 0; j < indent; j++) {
            html[k] = ' ';
          }
        }
      }
    }
  }
}

int main() {
  char html[] = "<div><b>Hello, world!</b></div>";

  beautify_html(html);

  printf("%s", html);

  return 0;
}