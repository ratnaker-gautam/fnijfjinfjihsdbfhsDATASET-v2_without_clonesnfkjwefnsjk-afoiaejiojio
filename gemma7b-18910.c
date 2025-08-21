//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html_code) {
  // Indent all tags and remove unnecessary whitespace
  char *p = html_code;
  char *start = NULL;
  int level = 0;

  while (*p) {
    if (strchr(p, "<") && strchr(p, ">")) {
      start = p;
      level++;
    } else if (strchr(p, "</")) {
      level--;
    }

    if (start && level > 0) {
      int num_spaces = level * 2;
      char *q = start;
      while (q < p) {
        *q++ = ' ';
      }
    }

    p++;
  }

  // Add line breaks after certain tags
  char *tags = "<p>, <div>, <h[1-6)]";
  char *t = strtok(tags, ",");

  while (t) {
    char *pattern = t;
    t = strtok(NULL, ",");

    if (strchr(html_code, pattern)) {
      char *p = strstr(html_code, pattern);
      p = strchr(p, '>');
      *p = '\n';
    }
  }

  return;
}

int main() {
  char html_code[] = "<p>This is a sample HTML code.</p>\n"
                       "<div>This is a nested div.</div>\n"
                       "<h3>This is a heading.</h3>\n"
                       "<p>This is another paragraph.</p>";

  beautify_html(html_code);

  printf("%s", html_code);

  return 0;
}