//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: immersive
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NESTING_LEVEL 10

static int indentation_level = 0;
static char indentation_buffer[MAX_NESTING_LEVEL];
static char output_buffer[MAX_LINE_LENGTH];
static int output_buffer_index = 0;

void emit_indentation() {
  for (int i = 0; i < indentation_level; i++) {
    output_buffer[output_buffer_index++] = ' ';
  }
}

void emit_line(char *line) {
  emit_indentation();
  strcat(output_buffer, line);
  strcat(output_buffer, "\n");
  output_buffer_index += strlen(line) + 1;
}

void beautify_html(char *input) {
  char *line = strtok(input, "\n");
  while (line) {
    if (strncmp(line, "<", 1) == 0) {
      indentation_level++;
      emit_line(line);
    } else if (strncmp(line, "</", 2) == 0) {
      indentation_level--;
      emit_line(line);
    } else {
      emit_line(line);
    }
    line = strtok(NULL, "\n");
  }
}

int main() {
  char *input =
      "<!DOCTYPE html>\n"
      "<html>\n"
      "  <head>\n"
      "    <title>Example</title>\n"
      "  </head>\n"
      "  <body>\n"
      "    <h1>Hello, world!</h1>\n"
      "    <p>This is an example of a simple HTML document.</p>\n"
      "  </body>\n"
      "</html>";

  beautify_html(input);

  printf("%s", output_buffer);

  return 0;
}