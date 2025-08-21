//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to remove leading and trailing whitespace from a string
char *trim(char *str) {
  int len = strlen(str);
  char *start = str;
  char *end = str + len - 1;

  while (*start == ' ' || *start == '\t') {
    start++;
  }

  while (*end == ' ' || *end == '\t') {
    end--;
  }

  *(end + 1) = '\0';

  return start;
}

// Function to indent a string with a given number of spaces
char *indent(char *str, int spaces) {
  char *new_str = malloc(strlen(str) + spaces + 1);
  memset(new_str, ' ', spaces);
  strcpy(new_str + spaces, str);

  return new_str;
}

// Function to beautify a single line of HTML
char *beautify_line(char *line) {
  line = trim(line);

  if (strlen(line) == 0) {
    return "\n";
  }

  char *new_line = malloc(MAX_LINE_LENGTH);
  int indent_level = 0;

  char *token = strtok(line, "<>");
  while (token != NULL) {
    if (strcmp(token, "/") == 0) {
      indent_level--;
    } else if (token[0] != '/') {
      new_line = strcat(new_line, indent(token, indent_level * 2));
      indent_level++;
    } else {
      new_line = strcat(new_line, token);
    }

    token = strtok(NULL, "<>");
  }

  return new_line;
}

// Function to beautify a whole HTML document
char *beautify_html(char *html) {
  char *new_html = malloc(MAX_LINE_LENGTH);
  char *line = strtok(html, "\n");

  while (line != NULL) {
    new_html = strcat(new_html, beautify_line(line));
    line = strtok(NULL, "\n");
  }

  return new_html;
}

int main() {
  char *html = "<html>\n<head>\n<title>Example</title>\n</head>\n<body>\n<h1>Hello, world!</h1>\n</body>\n</html>";
  char *beautified_html = beautify_html(html);

  printf("%s", beautified_html);

  free(beautified_html);

  return 0;
}