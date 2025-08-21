//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

// Function to beautify a line of HTML code
void beautify_line(char *line) {
  // Check if the line is a tag
  if (strncmp(line, "<", 1) == 0) {
    // If it is a tag, check if it is a self-closing tag
    if (strncmp(line, "<%=", 1) == 0) {
      // Self-closing tag, just close it
      line[1] = '>';
    } else {
      // Not self-closing, check if it has a closing tag
      char *closing_tag = strchr(line, '>');
      if (closing_tag) {
        // Closing tag found, close it and indent the line
        *closing_tag = '>';
        indent_line(line, closing_tag + 1);
      }
    }
  } else {
    // Not a tag, just indent the line
    indent_line(line, 0);
  }
}

// Function to indent a line of HTML code
void indent_line(char *line, int indent) {
  char *ptr = line;
  while (*ptr != '\0') {
    if (*ptr == '\n') {
      // New line, increment the indent
      indent++;
    }
    if (*ptr == ' ') {
      // Space, increment the indent if it's not already at the maximum
      if (indent < MAX_INDENT) {
        indent++;
      }
    }
    ptr++;
  }
  // Indent the line by the specified amount
  for (int i = 0; i < indent; i++) {
    *ptr++ = ' ';
  }
}

// Function to read input from the user and beautify the HTML code
void read_and_beautify() {
  char input[1024];
  printf("Enter HTML code (or press Enter for a default): ");
  fgets(input, 1024, stdin);
  // Remove any trailing newline characters
  input[strcspn(input, "\n")] = '\0';
  // Beautify the code line by line
  char *line = strtok(input, "\n");
  while (line != NULL) {
    beautify_line(line);
    line = strtok(NULL, "\n");
  }
  // Output the beautified HTML code
  printf("%s\n", input);
}

int main() {
  // Default input HTML code
  char input[] = "<html><body><p>This is a sample HTML code.</p></body></html>";
  // Beautify the code
  read_and_beautify();
  return 0;
}