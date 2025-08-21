//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to beautify HTML code
char *beautify_html(char *html) {
  // Allocate memory for the beautified HTML code
  char *beautified_html = malloc(strlen(html) * 2);
  if (beautified_html == NULL) {
    return NULL;
  }

  // Index of the character being processed in the HTML code
  int i = 0;

  // Index of the character being written to the beautified HTML code
  int j = 0;

  // Indentation level
  int indent_level = 0;

  // Flag to indicate whether the previous character was whitespace
  int previous_was_whitespace = 0;

  // Loop through the HTML code
  while (html[i] != '\0') {
    // Get the current character
    char c = html[i];

    // Handle whitespace
    if (isspace(c)) {
      // If the previous character was also whitespace, skip the current character
      if (previous_was_whitespace) {
        i++;
        continue;
      }

      // Otherwise, add a newline character to the beautified HTML code
      beautified_html[j++] = '\n';

      // Increase the indentation level
      indent_level++;

      // Add the appropriate number of spaces to the beautified HTML code
      for (int k = 0; k < indent_level; k++) {
        beautified_html[j++] = ' ';
      }

      // Set the flag to indicate that the previous character was whitespace
      previous_was_whitespace = 1;
    } else {
      // If the previous character was whitespace, add a space to the beautified HTML code
      if (previous_was_whitespace) {
        beautified_html[j++] = ' ';
      }

      // Add the current character to the beautified HTML code
      beautified_html[j++] = c;

      // If the current character is a '<', increase the indentation level
      if (c == '<') {
        indent_level++;
      }

      // If the current character is a '>', decrease the indentation level
      else if (c == '>') {
        indent_level--;
      }

      // Set the flag to indicate that the previous character was not whitespace
      previous_was_whitespace = 0;
    }

    // Increment the index of the character being processed in the HTML code
    i++;
  }

  // Add a newline character to the end of the beautified HTML code
  beautified_html[j++] = '\n';

  // Return the beautified HTML code
  return beautified_html;
}

// Function to test the HTML beautifier
int main() {
  // HTML code to be beautified
  char *html = "<html>\n<head>\n<title>HTML Beautifier</title>\n</head>\n<body>\n<h1>Hello, world!</h1>\n</body>\n</html>";

  // Beautify the HTML code
  char *beautified_html = beautify_html(html);

  // Print the beautified HTML code
  printf("%s", beautified_html);

  // Free the memory allocated for the beautified HTML code
  free(beautified_html);

  return 0;
}