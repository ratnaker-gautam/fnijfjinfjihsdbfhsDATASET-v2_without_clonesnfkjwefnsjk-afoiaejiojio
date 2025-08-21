//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void beautify(char *html) {
  char *token, *text, *tag, *new_html = NULL;
  int i, j, indent = 0;

  // Tokenize the HTML code
  token = strtok(html, " ");
  while (token != NULL) {
    if (strncmp(token, "<", 1) == 0) {
      // Start of a tag
      tag = token;
      while ((token = strtok(NULL, " ")) != NULL) {
        if (strncmp(token, "/", 1) == 0) {
          // End of a tag
          break;
        } else {
          // Add the text content of the tag to the new HTML
          text = token;
          new_html = realloc(new_html, strlen(new_html) + strlen(text) + 1);
          strcat(new_html, text);
        }
      }
      // Increment the indent level for the current tag
      indent++;
    } else if (strncmp(token, ">", 1) == 0) {
      // End of a tag
      indent--;
    }
    // Add the current token to the new HTML
    if (new_html != NULL) {
      strcat(new_html, token);
    }
  }

  // Indent the new HTML using spaces
  for (i = 0; i < indent; i++) {
    new_html = strcat(new_html, "    ");
  }

  // Print the beautified HTML
  printf("%s\n", new_html);

  // Free the memory allocated for the new HTML
  free(new_html);
}

int main() {
  char html[] = "<html><body><p>This is a paragraph of text.</p><p>This is another paragraph of text.</p></body></html>";
  beautify(html);
  return 0;
}