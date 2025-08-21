//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML code
char *beautify_html(char *html) {
  // Allocate memory for the beautified HTML code
  char *beautified_html = malloc(strlen(html) * 2);
  if (!beautified_html) {
    return NULL;
  }

  // Initialize the beautified HTML code
  beautified_html[0] = '\0';

  // Indentation level
  int indent_level = 0;

  // Iterate over the HTML code
  for (char *p = html; *p; p++) {
    // Ignore whitespace characters
    if (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') {
      continue;
    }

    // If the current character is '<', it's the start of a tag
    if (*p == '<') {
      // Add the indentation
      for (int i = 0; i < indent_level; i++) {
        strcat(beautified_html, "  ");
      }

      // Add the opening tag
      strcat(beautified_html, "<");

      // Increment the indentation level
      indent_level++;
    }
    // If the current character is '>', it's the end of a tag
    else if (*p == '>') {
      // Decrement the indentation level
      indent_level--;

      // Add the closing tag
      strcat(beautified_html, ">");

      // Add a newline character
      strcat(beautified_html, "\n");
    }
    // Otherwise, it's just a normal character
    else {
      // Add the character
      strncat(beautified_html, p, 1);
    }
  }

  // Return the beautified HTML code
  return beautified_html;
}

// Main function
int main() {
  // HTML code to beautify
  char *html = "<html>\n  <head>\n    <title>Hello, world!</title>\n  </head>\n  <body>\n    <h1>Hello, world!</h1>\n  </body>\n</html>";

  // Beautify the HTML code
  char *beautified_html = beautify_html(html);

  // Print the beautified HTML code
  printf("%s", beautified_html);

  // Free the memory allocated for the beautified HTML code
  free(beautified_html);

  // Return 0
  return 0;
}