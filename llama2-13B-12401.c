//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 80
#define INDENT_SIZE 4

void html_beautify(char *input_html) {
  char *output_html = NULL;
  char *current_line = NULL;
  char *previous_line = NULL;
  int line_number = 1;
  int indent_level = 0;

  // Tokenize the input HTML into individual lines
  char *tokens[100];
  int token_count = 0;
  char *token = strtok(input_html, "\n");
  while (token != NULL && token_count < 100) {
    tokens[token_count++] = token;
    token = strtok(NULL, "\n");
  }

  // Determine the maximum line length and total line count
  int max_line_length = 0;
  int total_line_count = 0;
  for (int i = 0; i < token_count; i++) {
    int this_line_length = strlen(tokens[i]);
    if (this_line_length > max_line_length) {
      max_line_length = this_line_length;
    }
    total_line_count++;
  }

  // Allocate memory for the output HTML
  output_html = malloc(max_line_length + 1);
  current_line = output_html;

  // Beautify the HTML
  for (int i = 0; i < token_count; i++) {
    // Check if the current line is a header or not
    if (strncmp(tokens[i], "<header", 7) == 0) {
      // Indent the current line and all subsequent lines
      indent_level++;
      *current_line++ = '\n';
      for (int j = 0; j < INDENT_SIZE; j++) {
        *current_line++ = ' ';
      }
    } else if (strncmp(tokens[i], "</header", 8) == 0) {
      // Decrement the indent level
      indent_level--;
    } else {
      // Add the current line to the output HTML
      strcpy(current_line, tokens[i]);
      current_line += strlen(tokens[i]);
      *current_line++ = '\n';
    }

    // Check if the current line is the last line of a header
    if (i + 1 == token_count && strncmp(tokens[i], "</header", 8) != 0) {
      // Add a closing header tag to the output HTML
      *current_line++ = '<';
      *current_line++ = '/';
      strcpy(current_line, "</header");
      current_line += strlen(current_line);
      *current_line++ = '>';
    }
  }

  // Add a final newline to the output HTML
  *current_line++ = '\n';

  // Print the output HTML
  printf("%s", output_html);

  // Free the memory allocated for the output HTML
  free(output_html);
}

int main() {
  char input_html[] = "<header><h1>Hello World!</h1><p>This is a paragraph of text.</p></header>";
  html_beautify(input_html);
  return 0;
}