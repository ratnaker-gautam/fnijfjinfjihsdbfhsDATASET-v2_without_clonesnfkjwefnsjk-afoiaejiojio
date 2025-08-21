//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *line, *start, *end, *prev;
  int indent = 0;
  char *output = malloc(strlen(input) * 2);

  // Iterate through each line of the input
  for (line = strtok(input, "\n"); line != NULL; line = strtok(NULL, "\n")) {
    // Check if the line is a tag or a text
    if (strncmp(line, "<", 1) == 0) {
      // Tag start
      start = line;
      end = strchr(start, ">");
      if (end == NULL) {
        // Error: malformed tag
        continue;
      }
      // Check if the tag has a closing slash
      if (end[1] == '/') {
        // Self-closing tag
        end[0] = '>';
      }
      // Indent the tag
      for (prev = start; prev < end; prev++) {
        if (*prev == ' ') {
          indent++;
        }
      }
      // Output the indented tag
      output = realloc(output, (strlen(output) + indent * 4) * 2);
      for (prev = start; prev < end; prev++) {
        if (*prev == ' ') {
          output[indent * 4] = ' ';
          output[indent * 4 + 1] = *prev;
        } else {
          output[indent * 4] = *prev;
        }
      }
      output[indent * 4 + 1] = '\n';
    } else {
      // Text
      output = realloc(output, strlen(output) + strlen(line) * 2);
      strcat(output, line);
      strcat(output, "\n");
    }
  }
  // Free the memory
  free(input);
  input = output;
}

int main() {
  char *input = "This is a sample HTML code:\n"
                 "<p>This is a paragraph of text.</p>\n"
                 "<ul>\n"
                 "  <li>This is the first list item.</li>\n"
                 "  <li>This is the second list item.</li>\n"
                 "</ul>\n"
                 "<b>This text is bold.</b>";
  html_beautify(input);
  printf("%s\n", input);
  return 0;
}