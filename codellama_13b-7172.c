//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: excited
/*
 * HTML Beautifier Example Program
 *
 * Written in excited style
 *
 * Author: [Your Name]
 * Date: [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML
void beautify_html(char *html) {
  char *new_html = malloc(strlen(html) + 1);
  int i, j, k;
  int tag_start, tag_end;
  char tag_name[100];

  // Loop through each character in the HTML
  for (i = 0, j = 0, k = 0; i < strlen(html); i++) {
    // Check if the character is a tag
    if (html[i] == '<') {
      // Check if the tag is a start tag
      if (html[i + 1] == '/') {
        // Get the tag name
        for (j = 2; html[i + j] != '>'; j++) {
          tag_name[j - 2] = html[i + j];
        }
        // Add a newline before the start tag
        new_html[k++] = '\n';
        // Add the start tag
        for (j = 0; j < strlen(tag_name); j++) {
          new_html[k++] = tag_name[j];
        }
      } else {
        // Get the tag name
        for (j = 1; html[i + j] != '>'; j++) {
          tag_name[j - 1] = html[i + j];
        }
        // Add a newline before the end tag
        new_html[k++] = '\n';
        // Add the end tag
        for (j = 0; j < strlen(tag_name); j++) {
          new_html[k++] = tag_name[j];
        }
        // Add a newline after the end tag
        new_html[k++] = '\n';
      }
    } else {
      // Add the character to the new HTML
      new_html[k++] = html[i];
    }
  }

  // Add a newline at the end of the new HTML
  new_html[k++] = '\n';

  // Print the new HTML
  printf("%s", new_html);

  // Free the memory allocated for the new HTML
  free(new_html);
}

// Main function
int main() {
  // HTML to be beautified
  char html[] = "<html><body><h1>Hello World!</h1></body></html>";

  // Call the beautify_html function
  beautify_html(html);

  return 0;
}