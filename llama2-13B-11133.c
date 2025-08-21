//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_DEPTH 5
#define INDENT_SIZE 4

void html_beautify(char *html) {
  int depth = 0;
  char *ptr = html;
  char *start_tag = NULL;
  char *end_tag = NULL;
  char *current_tag = NULL;
  char *next_tag = NULL;
  char buffer[1024];

  while (*ptr != 0) {
    if (*ptr == '<') {
      start_tag = ptr;
      ptr = strchr(start_tag, '>');
      if (ptr == NULL) {
        printf("Error: Malformed HTML tag found at line %d\n", __LINE__);
        return;
      }
      end_tag = ptr + 1;
      current_tag = start_tag;
      next_tag = end_tag;

      if (depth == 0) {
        // Start of a new tag
        depth++;
        html_beautify(current_tag);
        depth--;
      } else {
        // Inside a tag
        if (strcmp(current_tag, "div") == 0) {
          // Special case for div tags
          html_beautify(current_tag + 3);
        } else {
          // Recursively call beautify for the current tag
          html_beautify(current_tag + 1);
        }
      }

      // Move to the next tag
      ptr = next_tag;
    } else if (*ptr == '>') {
      // End of a tag
      depth--;
    }

    // Add whitespace between tags
    if (depth > 0) {
      strcat(buffer, " ");
    }

    // Add the current tag to the buffer
    strcat(buffer, current_tag);

    // Move to the next character
    ptr++;
  }

  // Add the final newline
  strcat(buffer, "\n");

  // Print the beautified HTML
  printf("%s\n", buffer);
}

int main() {
  char html[] = "<div><p>This is a paragraph of text.</p><b>This is a bold sentence.</b></div>";
  html_beautify(html);
  return 0;
}