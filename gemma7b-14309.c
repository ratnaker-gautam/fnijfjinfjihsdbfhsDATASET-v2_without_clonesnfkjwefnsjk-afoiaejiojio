//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE] = "This is a sample text that will be beautified.\nIt can contain any number of lines and words, but I will format it into a more readable form.\n";

  // Configurable beautifier style
  int indent_width = 2;
  int line_number_offset = 1;
  int show_line_numbers = 1;

  // Beautify the text
  beautify_text(buffer, indent_width, line_number_offset, show_line_numbers);

  // Print the beautified text
  printf("%s", buffer);

  return 0;
}

void beautify_text(char *text, int indent_width, int line_number_offset, int show_line_numbers) {
  // Calculate the number of lines in the text
  int num_lines = count_lines(text);

  // Allocate memory for the beautified text
  char *beautified_text = malloc(num_lines * MAX_BUFFER_SIZE);

  // Indent the first line
  beautified_text[0] = '\t' * indent_width;

  // Format the remaining lines
  for (int i = 1; i < num_lines; i++) {
    beautified_text[i] = '\t' * indent_width + ' ';
  }

  // Add line numbers if requested
  if (show_line_numbers) {
    for (int i = 0; i < num_lines; i++) {
      sprintf(beautified_text + i * MAX_BUFFER_SIZE, "%d. ", i + line_number_offset);
    }
  }

  // Copy the beautified text to the original buffer
  strcpy(text, beautified_text);

  // Free the memory allocated for the beautified text
  free(beautified_text);
}

int count_lines(char *text) {
  int num_lines = 1;
  char *p = text;

  while (*p) {
    if (*p == '\n') {
      num_lines++;
    }
    p++;
  }

  return num_lines;
}