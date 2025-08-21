//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void beautify_html(char *html) {
  char *p = html;
  char *q = NULL;
  int indent = 0;

  // Iterate over the HTML code, inserting line breaks and indents as needed
  while (*p) {
    // Open tags
    if (*p == '<') {
      q = strchr(p, '>');
      int tag_length = q - p;
      int num_spaces = 2 + tag_length;
      for (int i = 0; i < num_spaces; i++) {
        printf(" ");
      }
      indent++;
    }

    // Closing tags
    else if (*p == '>') {
      q = strchr(p, '<');
      int tag_length = q - p;
      indent--;
      for (int i = 0; i < tag_length; i++) {
        printf(" ");
      }
    }

    // Text
    else {
      printf("%c", *p);
    }

    p++;
  }

  printf("\n");
}

int main() {
  char html[] = "<p><b>This is a bold text</b></p>"
                   "<div>This is a div element with some <strong>text</strong>.</div>";

  beautify_html(html);

  return 0;
}