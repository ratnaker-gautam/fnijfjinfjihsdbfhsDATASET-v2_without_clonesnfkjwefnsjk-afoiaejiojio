//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Given a string containing HTML code, this function will indent the code
 * and return a new string.
 */
char *beautify(char *html) {
  // Find the length of the input string.
  int len = strlen(html);

  // Create a new string to store the beautified HTML.
  char *beautified = malloc(len * 2);

  // Keep track of the current indentation level.
  int level = 0;

  // Iterate over the input string.
  for (int i = 0; i < len; i++) {
    // Handle whitespace.
    if (isspace(html[i])) {
      // If the whitespace is a newline, then increase the indentation level.
      if (html[i] == '\n') {
        level++;
        strcat(beautified, "\n");

        // If the whitespace is not a newline, then copy it to the beautified string.
      } else {
        strcat(beautified, " ");
      }

      // Handle tags.
    } else if (html[i] == '<') {
      // If the tag is an opening tag, then increase the indentation level.
      if (html[i + 1] != '/') {
        level++;
        strcat(beautified, "<");

        // If the tag is a closing tag, then decrease the indentation level.
      } else {
        level--;
        strcat(beautified, "</");
      }

      // Copy the tag to the beautified string.
      while (html[i] != '>') {
        strcat(beautified, &html[i]);
        i++;
      }

      // Add a newline to the beautified string.
      strcat(beautified, ">\n");

      // Handle text.
    } else {
      // Copy the text to the beautified string.
      strcat(beautified, &html[i]);
    }
  }

  // Return the beautified string.
  return beautified;
}

// Test the beautifier.
int main() {
  char *html = "<html>\n<head>\n<title>Hello, world!</title>\n</head>\n<body>\n<h1>Hello, world!</h1>\n</body>\n</html>";
  printf("%s", beautify(html));

  return 0;
}