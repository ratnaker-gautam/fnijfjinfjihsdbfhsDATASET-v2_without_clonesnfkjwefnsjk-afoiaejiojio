//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *output = malloc(strlen(input) * 2);
  char *cur, *prev, *line_start;
  int line_num = 1;
  int indent = 0;

  // Iterate through each line of the input HTML code
  for (cur = input; *cur != '\0'; cur++) {
    // Check if the current character is a newline
    if (*cur == '\n') {
      // If it is, increment the line number and reset the indent
      line_num++;
      indent = 0;
    }

    // If the current character is not a newline, check if it is a tag start
    if (*cur == '<') {
      // If it is, save the current position and skip over the tag name
      prev = cur;
      while (*(cur + 1) != '>') {
        cur++;
      }
      cur++;

      // Determine the tag name and check if it needs to be indented
      char *tag_name = prev;
      while (*tag_name != '>') {
        tag_name++;
      }
      if (strcmp(tag_name, "body") != 0 && strcmp(tag_name, "html") != 0) {
        // If the tag name is not "body" or "html", indent the line
        if (indent < MAX_INDENT) {
          output[indent++] = ' ';
        }
      }

      // Add the tag name to the output
      strcpy(output + indent, tag_name);
      indent += strlen(tag_name);
    }

    // If the current character is a space, add a space to the output
    if (*cur == ' ') {
      output[indent++] = ' ';
    }

    // Add the current character to the output
    output[indent] = *cur;
  }

  // Add a final newline to the output
  output[indent] = '\n';

  // Print the beautifully formatted HTML code
  printf("%s\n", output);

  // Free the output memory
  free(output);
}

int main() {
  char input[] = "<html>\n<body>\n<p>This is a messy HTML code.</p>\n<ul>\n<li>Item 1</li>\n<li>Item 2</li>\n</ul>\n<p>This is another messy HTML code.</p>\n</body>\n</html>";
  html_beautify(input);
  return 0;
}