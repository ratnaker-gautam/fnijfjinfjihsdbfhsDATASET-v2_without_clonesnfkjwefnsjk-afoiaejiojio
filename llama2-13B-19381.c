//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to beautify HTML code
void html_beautify(char *input) {
  // Step 1: Remove unnecessary whitespace
  char *ptr = input;
  while (*ptr != '\0') {
    if (isspace(*ptr)) {
      ptr[0] = '\0';
    }
    ptr++;
  }

  // Step 2: Indent the code
  int level = 0;
  for (ptr = input; *ptr != '\0'; ptr++) {
    if (*ptr == '<') {
      level++;
    } else if (*ptr == '>') {
      level--;
    }
    if (level > 0) {
      ptr[0] = ' ';
    }
  }

  // Step 3: Remove redundant tags
  ptr = input;
  while (*ptr != '\0') {
    if (*ptr == '<') {
      char *end = strchr(ptr + 1, '>');
      if (end != NULL) {
        *end = '\0';
      }
      ptr = end + 1;
    } else {
      ptr++;
    }
  }

  // Step 4: Wrap long lines
  char line[1024];
  char *line_start = NULL;
  for (ptr = input; *ptr != '\0'; ptr++) {
    if (*ptr == '\n') {
      if (line_start != NULL) {
        // Wrap the line
        char *wrap_start = line_start;
        char *wrap_end = ptr - 1;
        strcpy(line, wrap_start);
        line[wrap_end - wrap_start] = '\0';
        *ptr = '\0';
      } else {
        line_start = ptr;
      }
    }
  }

  // Step 5: Pretty print the code
  for (ptr = input; *ptr != '\0'; ptr++) {
    if (*ptr == '\n') {
      printf("%s\n", line);
      line_start = NULL;
    } else if (*ptr == ' ') {
      if (line_start != NULL) {
        printf("%s ", line);
        line_start = NULL;
      }
    } else {
      if (line_start != NULL) {
        printf("%s%c", line, *ptr);
      } else {
        printf("%c", *ptr);
      }
    }
  }
}

int main() {
  char input[] = "<html><body><p>This is a <b>beautiful</b> sentence.</p><p>But it's <i>ugly</i> when <em>unformatted</em>.</p></body></html>";
  html_beautify(input);
  return 0;
}