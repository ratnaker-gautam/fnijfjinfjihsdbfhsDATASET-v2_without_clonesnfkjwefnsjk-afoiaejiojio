//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to beautify HTML code
void html_beautify(char *input) {
  // Variables to store current and previous indices
  int current = 0;
  int previous = 0;

  // Variables to store tags and their indices
  char *tag = NULL;
  int tag_index = 0;

  // Loop through input string
  for (int i = 0; input[i] != '\0'; i++) {
    // Check if current character is a tag
    if (input[i] == '<') {
      // Find the closing tag
      for (int j = i + 1; input[j] != '\0'; j++) {
        if (input[j] == '>') {
          // Calculate the index of the closing tag
          tag_index = j - i;

          // Check if the tag is self-closing
          if (tag_index == 0 || input[j - 1] == '/') {
            // Remove the self-closing tag
            input[i] = '\0';
            break;
          }

          // Find the opening tag
          for (int k = i - 1; k >= 0; k--) {
            if (input[k] == '<') {
              // Calculate the index of the opening tag
              int opening_index = k - i + 1;

              // Check if the opening tag is a self-closing tag
              if (opening_index == 0 || input[k - 1] == '/') {
                // Remove the self-closing tag
                input[i] = '\0';
                break;
              }
            }
          }

          // Remove the closing tag
          memmove(input + i, input + j + 1, strlen(input + j + 1) + 1);
          i += tag_index;
          break;
        }
      }
    }

    // Check if the current character is a whitespace
    if (isspace(input[i])) {
      // Check if the previous character is a whitespace
      if (isspace(input[previous])) {
        // Remove the whitespace
        input[i] = '\0';
      }
    }

    // Update previous and current indices
    previous = current;
    current = i;
  }

  // Remove any remaining whitespace
  for (int i = 0; input[i] != '\0'; i++) {
    if (isspace(input[i])) {
      input[i] = '\0';
    }
  }
}

// Example usage
int main() {
  char input[] = "<div><p>Hello world!</p><span>This is a <b>beautiful</b> sentence.</span></div>";
  html_beautify(input);
  printf("%s\n", input);
  return 0;
}