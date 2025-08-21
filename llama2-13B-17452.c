//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Function to recursively traverse the HTML tree and beautify the code
void html_beautify(char *html) {
  // Initialize the current state of the HTML tree
  char *cur_tag = html;
  char *prev_tag = NULL;
  int level = 0;

  // Loop through the HTML code and perform beautification
  while (*html != '\0') {
    // Check for opening tags
    if (*html == '<') {
      // Save the current state of the HTML tree
      prev_tag = cur_tag;

      // Find the closing tag of the current element
      char *closing_tag = strchr(html, '>');
      if (closing_tag == NULL) {
        // This is an unclosed tag, error out
        printf("Error: Unclosed tag found in HTML code\n");
        return;
      }

      // Calculate the indentation level for the current element
      level = strcspn(html, "<");

      // Recursively traverse the HTML tree for the current element
      html_beautify(html + 1);

      // Update the current state of the HTML tree
      cur_tag = prev_tag;

      // Remove the closing tag from the HTML code
      *closing_tag = '\0';

      // Indent the current element
      for (int i = 0; i < level; i++) {
        *cur_tag++ = ' ';
      }

      // Add a newline if the current element is a block-level element
      if (strchr(cur_tag, '\n') == NULL) {
        *cur_tag++ = '\n';
      }

      // Update the previous tag with the closing tag
      prev_tag = closing_tag + 1;
    } else {
      // This is a text node, just add a space
      *cur_tag++ = ' ';
    }

    // Move to the next character in the HTML code
    html++;
  }
}

int main() {
  // Take the HTML code as input from the user
  printf("Enter the HTML code: ");
  char html[1024];
  fgets(html, 1024, stdin);

  // Beautify the HTML code
  html_beautify(html);

  // Print the beautified HTML code
  printf("%s\n", html);

  return 0;
}