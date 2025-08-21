//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML code
char *beautify_html(char *html) {
  // Allocate memory for the beautified HTML code
  char *beautified_html = malloc(strlen(html) * 2);

  // Initialize the beautified HTML code
  beautified_html[0] = '\0';

  // Loop through each character in the HTML code
  for (int i = 0; i < strlen(html); i++) {
    // Check if the current character is a '<' character
    if (html[i] == '<') {
      // Append the current character to the beautified HTML code
      strcat(beautified_html, "<");

      // Loop through the next characters until a '>' character is found
      for (int j = i + 1; j < strlen(html); j++) {
        // Check if the current character is a '>' character
        if (html[j] == '>') {
          // Append the current character to the beautified HTML code
          strcat(beautified_html, ">");

          // Increment the counter
          i = j;

          // Break out of the loop
          break;
        }
      }
    } else {
      // Append the current character to the beautified HTML code
      strncat(beautified_html, &html[i], 1);
    }
  }

  // Return the beautified HTML code
  return beautified_html;
}

// Main function
int main() {
  // Sample HTML code
  char *html = "<html><head><title>Hello World</title></head><body><h1>Hello World!</h1></body></html>";

  // Beautify the HTML code
  char *beautified_html = beautify_html(html);

  // Print the beautified HTML code
  printf("%s\n", beautified_html);

  // Free the memory allocated for the beautified HTML code
  free(beautified_html);

  return 0;
}