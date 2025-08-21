//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to beautify HTML code
void html_beautify(char *input) {
  // Variables to store current and previous tags
  char *current = NULL;
  char *previous = NULL;

  // Variables to store tag name and attributes
  char *tag_name = NULL;
  char *attr = NULL;

  // Variables to store opening and closing tags
  char *opening_tag = NULL;
  char *closing_tag = NULL;

  // Variables to store current line and column numbers
  int line = 1;
  int col = 1;

  // Iterate over each character in the input string
  for (int i = 0; i < strlen(input); i++) {
    // Check if the current character is a opening tag
    if (input[i] == '<') {
      // Reset current and previous tags
      current = NULL;
      previous = NULL;

      // Check if the next character is a space or not
      if (i + 1 < strlen(input) && input[i + 1] == ' ') {
        // If it is, then skip it
        i++;
      }

      // Get the tag name
      tag_name = strtok(input + i + 1, " ");

      // Check if the tag name is not empty
      if (tag_name != NULL && strlen(tag_name) > 0) {
        // Store the tag name and move to the next character
        current = tag_name;
        i += strlen(tag_name) - 1;

        // Check if the next character is a space or not
        if (i + 1 < strlen(input) && input[i + 1] == ' ') {
          // If it is, then skip it
          i++;
        }

        // Get the attributes
        attr = strtok(NULL, " ");

        // Check if the attributes are not empty
        if (attr != NULL && strlen(attr) > 0) {
          // Store the attributes and move to the next character
          opening_tag = current;
          closing_tag = attr;
          break;
        }
      }
    }

    // Check if the current character is a closing tag
    else if (input[i] == '>') {
      // Check if the previous tag is not null
      if (previous != NULL) {
        // If it is, then close the previous tag
        printf("</%s>\n", previous);
        previous = NULL;
      }

      // Check if the current tag is not null
      if (current != NULL) {
        // If it is, then print the current tag
        printf("<%s%s%s>\n", opening_tag, attr, closing_tag);

        // Reset the current and previous tags
        current = NULL;
        previous = NULL;
      }
    }

    // Check if the current character is a space
    else if (input[i] == ' ') {
      // If it is, then move to the next character
      i++;
    }

    // Check if the current character is a newline
    else if (input[i] == '\n') {
      // If it is, then increment the line number
      line++;
      col = 1;
    }

    // Check if the current character is a tab
    else if (input[i] == '\t') {
      // If it is, then increment the colum number
      col++;
    }
  }

  // Check if the previous tag is not null
  if (previous != NULL) {
    // If it is, then print the previous tag
    printf("</%s>\n", previous);
  }
}

int main() {
  char input[] = "<html><body><p>This is a <b>beautiful</b> paragraph.</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";

  // Beautify the HTML code
  html_beautify(input);

  return 0;
}