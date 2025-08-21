//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

char *beautify(char *html) {
  char *result = malloc(strlen(html) * 2);
  int indent_level = 0;
  char *current_line = strtok(html, "\n");
  while (current_line != NULL) {
    // Remove leading whitespace
    while (*current_line == ' ' || *current_line == '\t') {
      current_line++;
    }

    // Determine the indentation level
    int i;
    for (i = 0; i < indent_level; i++) {
      strcat(result, "  ");
    }

    // Add the current line to the result
    strcat(result, current_line);
    strcat(result, "\n");

    // Determine the next indentation level
    if (strstr(current_line, "<") != NULL && strstr(current_line, ">") != NULL) {
      if (strstr(current_line, "</") == NULL) {
        indent_level++;
      } else {
        indent_level--;
      }
    }

    // Get the next line
    current_line = strtok(NULL, "\n");
  }

  return result;
}

int main() {
  char *html = "<html>\n"
                "  <head>\n"
                "    <title>My Awesome Website</title>\n"
                "  </head>\n"
                "  <body>\n"
                "    <h1>Welcome to my website!</h1>\n"
                "    <p>This is my first website. I'm so excited to share it with you!</p>\n"
                "  </body>\n"
                "</html>";

  char *beautified_html = beautify(html);

  printf("Original HTML:\n%s\n", html);
  printf("Beautified HTML:\n%s\n", beautified_html);

  free(beautified_html);

  return 0;
}