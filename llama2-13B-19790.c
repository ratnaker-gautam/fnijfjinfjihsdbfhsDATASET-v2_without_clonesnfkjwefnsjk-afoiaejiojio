//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: irregular
// The HTML Beautifier

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to beautify HTML tags
void beauty(char *html) {
  char *token;
  int i, j;
  char open_tags[100];
  char close_tags[100];

  // Initialize open and close tags arrays
  for (i = 0; i < 100; i++) {
    open_tags[i] = '\0';
    close_tags[i] = '\0';
  }

  // Tokenize HTML tags
  token = strtok(html, "<");
  while (token != NULL && token[0] != '\0') {
    // Check if the current token is an open tag
    if (token[0] == '<') {
      // Add the current token to the open tags array
      strcat(open_tags, token);
    } else {
      // Check if the current token is a close tag
      if (token[0] == '>') {
        // Find the corresponding open tag in the open tags array
        for (i = 0; i < 100; i++) {
          if (strcmp(open_tags[i], token) == 0) {
            // Add the current token to the close tags array
            strcat(close_tags, token);
            break;
          }
        }
      }
    }
    // Get the next token
    token = strtok(NULL, "<");
  }

  // Beautify the HTML tags
  for (i = 0; i < 100; i++) {
    if (open_tags[i] != '\0') {
      // Add a space before the opening tag
      html = strcat(html, " ");
      html = strcat(html, open_tags[i]);
      // Add a space after the closing tag
      html = strcat(html, " ");
      html = strcat(html, close_tags[i]);
    }
  }

  // Print the beautified HTML
  printf("%s\n", html);
}

// Main function
int main() {
  char html[] = "<html><body><p>This is a paragraph of text.</p><b>This is a bold sentence.</b></body></html>";

  beauty(html);

  return 0;
}