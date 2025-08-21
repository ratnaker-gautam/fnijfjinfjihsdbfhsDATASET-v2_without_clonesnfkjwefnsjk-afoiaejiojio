//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4

void beautify(char *html) {
  char *line, *token, *next;
  int indent = 0;
  int line_length = 0;

  // Tokenize the HTML code into individual lines
  line = strtok(html, "\n");
  while (line != NULL) {
    // Check if the line is empty or consists only of whitespace
    if (strlen(line) == 0 || isspace(line[0])) {
      // Skip empty or whitespace-only lines
      line = strtok(NULL, "\n");
      continue;
    }

    // Count the number of tokens in the line
    token = strtok(line, " ");
    while (token != NULL) {
      line_length += strlen(token);
      token = strtok(NULL, " ");
    }

    // Check if the line exceeds the maximum line length
    if (line_length > MAX_LINE_LENGTH) {
      // If the line exceeds the maximum length, wrap it to the next line
      printf("Wrapping line %s to the next line...\n", line);
      indent += MAX_INDENT;
      line_length = 0;
    }

    // Output the wrapped line with proper indentation
    printf("%s%*s%s\n", "    ", indent, "    ", line);

    // Advance to the next line
    line = strtok(NULL, "\n");
  }
}

int main() {
  char html[] = "<html>\n<head><title>Beautified HTML</title></head>\n<body>\n<p>This is a paragraph of text that is too long to fit on one line.</p>\n<p>This is another paragraph of text that is too long to fit on one line.</p>\n</body></html>";

  // Beautify the HTML code
  beautify(html);

  return 0;
}