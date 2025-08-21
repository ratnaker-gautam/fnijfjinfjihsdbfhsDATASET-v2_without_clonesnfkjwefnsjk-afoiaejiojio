//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: cheerful
#include <stdio.h>
#include <string.h>

// Function to beautify HTML code
void beautify_html(char* html) {
  // Initialize variables
  int i, j, k;
  char new_html[1000];
  char line[100];

  // Loop through each line of the HTML code
  for (i = 0; i < strlen(html); i++) {
    // Copy the current line of HTML code to the new array
    for (j = 0; j < 100; j++) {
      new_html[j] = html[i + j];
    }

    // Check if the line is a tag
    if (new_html[0] == '<') {
      // Check if the tag is a closing tag
      if (new_html[1] == '/') {
        // Check if the tag is a self-closing tag
        if (new_html[2] == '/') {
          // Remove the self-closing tag
          for (j = 3; j < strlen(new_html); j++) {
            new_html[j - 3] = new_html[j];
          }
        } else {
          // Remove the closing tag
          for (j = 2; j < strlen(new_html); j++) {
            new_html[j - 2] = new_html[j];
          }
        }
      } else {
        // Check if the tag is a self-closing tag
        if (new_html[strlen(new_html) - 2] == '/') {
          // Remove the self-closing tag
          for (j = strlen(new_html) - 3; j >= 0; j--) {
            new_html[j] = new_html[j + 3];
          }
        }
      }
    }

    // Add the new line to the output
    strcat(line, new_html);
    strcat(line, "\n");
  }

  // Print the output
  printf("%s", line);
}

int main() {
  // Sample HTML code
  char html[] = "<html><head><title>Hello World</title></head><body><h1>Welcome to the jungle</h1><p>This is a sample paragraph.</p></body></html>";

  // Call the beautify_html function
  beautify_html(html);

  return 0;
}