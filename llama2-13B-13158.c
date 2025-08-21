//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define INDENT_SIZE 4

void html_beautify(char *html) {
  char *line, *token, *cur_line, *next_line;
  int line_length, indent_level, in_tag = 0;
  char *tag_open, *tag_close;

  // Initialize variables
  line_length = 0;
  indent_level = 0;
  in_tag = 0;
  tag_open = NULL;
  tag_close = NULL;

  // Tokenize the input HTML
  for (line = html; *line != '\0'; line++) {
    if (*line == '<') {
      in_tag = 1;
      tag_open = line;
    } else if (*line == '>') {
      tag_close = line;
      if (in_tag) {
        in_tag = 0;
        indent_level += INDENT_SIZE;
      }
    } else if (*line == '/') {
      if (tag_open && tag_close) {
        // Close a tag
        char *close_tag = tag_close;
        tag_open = NULL;
        tag_close = NULL;
        in_tag = 0;
        indent_level -= INDENT_SIZE;
        line_length = 0;
        continue;
      }
    } else if (*line == ' ' || *line == '\t') {
      // Ignore whitespace
      continue;
    } else {
      // Add to the current line
      line_length += strlen(line);
    }
  }

  // Format the HTML
  cur_line = html;
  next_line = NULL;
  while (cur_line != NULL) {
    // Check for empty lines
    if (cur_line[0] == '\n' && cur_line[1] == '\0') {
      // Remove empty lines
      *cur_line = '\0';
    } else {
      // Add indentation for opening tags
      if (in_tag) {
        for (int i = 0; i < indent_level; i++) {
          *cur_line = ' ';
          cur_line++;
        }
      }

      // Add whitespace before tags
      if (tag_open && tag_close) {
        for (int i = 0; i < (tag_close - tag_open); i++) {
          *cur_line = ' ';
          cur_line++;
        }
      }

      // Add closing bracket for self-closing tags
      if (tag_close && tag_open) {
        *cur_line = '>';
        cur_line++;
      }

      // Add newline for new lines
      if (next_line == NULL) {
        *cur_line = '\n';
        cur_line++;
      }

      // Update next line
      next_line = cur_line;
    }

    // Update current line
    cur_line++;
  }

  // Remove trailing newline
  if (next_line != NULL) {
    *next_line = '\0';
  }

  // Print the formatted HTML
  printf("%s\n", html);
}

int main() {
  char html[] = "<html><body><p>This is a <b>beautiful</b> paragraph</p></body></html>";
  html_beautify(html);
  return 0;
}