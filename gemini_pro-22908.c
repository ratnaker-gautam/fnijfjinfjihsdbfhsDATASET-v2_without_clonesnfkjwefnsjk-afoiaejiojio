//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML code
char *beautify_html(char *html) {
  // Allocate memory for the beautified HTML code
  char *beautified_html = malloc(strlen(html) * 2);
  if (beautified_html == NULL) {
    return NULL;
  }

  // Initialize the beautified HTML code
  strcpy(beautified_html, "");

  // Iterate over the HTML code
  int i = 0;
  while (html[i] != '\0') {
    // Check if the current character is a '<'
    if (html[i] == '<') {
      // Check if the next character is a '/'
      if (html[i + 1] == '/') {
        // Check if the next character is a '>'
        if (html[i + 2] == '>') {
          // Append a newline to the beautified HTML code
          strcat(beautified_html, "\n");
        }
      } else {
        // Append the current character to the beautified HTML code
        strcat(beautified_html, &html[i]);
      }
    } else {
      // Append the current character to the beautified HTML code
      strcat(beautified_html, &html[i]);
    }

    // Increment the index
    i++;
  }

  // Return the beautified HTML code
  return beautified_html;
}

// Main function
int main() {
  // Define the HTML code to be beautified
  char *html = "<html>\n<head>\n<title>Beautify HTML</title>\n</head>\n<body>\n<h1>Hello, world!</h1>\n</body>\n</html>";

  // Beautify the HTML code
  char *beautified_html = beautify_html(html);

  // Print the beautified HTML code
  printf("%s", beautified_html);

  // Free the allocated memory
  free(beautified_html);

  return 0;
}