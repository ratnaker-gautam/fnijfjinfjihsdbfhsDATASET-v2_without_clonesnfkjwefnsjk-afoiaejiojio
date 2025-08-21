//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum length of a line
#define MAX_LINE_LENGTH 1024

// Maximum number of lines
#define MAX_LINES 1000

// Indentation level
#define INDENT_LEVEL 2

// Output file
FILE *output_file;

// Current line
char line[MAX_LINE_LENGTH];

// Current line number
int line_number;

// Current indentation level
int indentation_level;

// Function to write a line to the output file
void write_line() {
  // Increase the line number
  line_number++;

  // Write the line to the output file
  fprintf(output_file, "%s\n", line);
}

// Function to indent a line
void indent_line() {
  // Add the appropriate number of spaces to the line
  for (int i = 0; i < indentation_level; i++) {
    strcat(line, " ");
  }
}

// Function to parse a line of HTML
void parse_line(char *line) {
  // Check if the line is empty
  if (strlen(line) == 0) {
    return;
  }

  // Check if the line is a comment
  if (line[0] == '<' && line[1] == '!' && line[2] == '-') {
    // Skip the comment
    while (strcmp(line, "-->") != 0) {
      line++;
    }
    line += 3;
  }

  // Check if the line is a tag
  else if (line[0] == '<') {
    // Get the tag name
    char *tag_name = strtok(line, " ");

    // Check if the tag is a closing tag
    if (tag_name[0] == '/') {
      // Decrease the indentation level
      indentation_level -= INDENT_LEVEL;

      // Write the closing tag
      indent_line();
      write_line();
    }

    // Check if the tag is a self-closing tag
    else if (line[strlen(line) - 2] == '/') {
      // Write the self-closing tag
      indent_line();
      write_line();
    }

    // Check if the tag is an opening tag
    else {
      // Increase the indentation level
      indentation_level += INDENT_LEVEL;

      // Write the opening tag
      indent_line();
      write_line();
    }
  }

  // Check if the line is text
  else {
    // Write the text
    indent_line();
    write_line();
  }
}

// Function to beautify a string of HTML
char *beautify_html(char *html) {
  // Create a temporary file to store the beautified HTML
  FILE *temp_file = tmpfile();

  // Write the beautified HTML to the temporary file
  output_file = temp_file;
  line_number = 0;
  indentation_level = 0;
  char *line = strtok(html, "\n");
  while (line != NULL) {
    parse_line(line);
    line = strtok(NULL, "\n");
  }
  output_file = stdout;

  // Copy the beautified HTML from the temporary file to a string
  fseek(temp_file, 0, SEEK_SET);
  char *beautified_html = malloc(sizeof(char) * MAX_LINES * MAX_LINE_LENGTH);
  int i = 0;
  while (fgets(line, MAX_LINE_LENGTH, temp_file)) {
    strcpy(beautified_html + i, line);
    i += strlen(line);
  }
  beautified_html[i] = '\0';

  // Close the temporary file
  fclose(temp_file);

  // Return the beautified HTML
  return beautified_html;
}

// Main function
int main() {
  // Get the HTML from the user
  char *html = "<h1>Hello, world!</h1>";

  // Beautify the HTML
  char *beautified_html = beautify_html(html);

  // Print the beautified HTML
  printf("%s\n", beautified_html);

  // Free the beautified HTML
  free(beautified_html);

  return 0;
}