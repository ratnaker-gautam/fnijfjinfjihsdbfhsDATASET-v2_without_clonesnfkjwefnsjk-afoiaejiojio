//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4
#define SPACE_SIZE 2

void beautify(char* html) {
  int i, j, k, l;
  char* line = html;
  char* prev_line = NULL;
  char* curr_line = NULL;
  char* next_line = NULL;
  char tabs[TAB_SIZE];
  char spaces[SPACE_SIZE];

  // Initialize tabs and spaces arrays
  for (i = 0; i < TAB_SIZE; i++) {
    tabs[i] = '\t';
  }
  for (i = 0; i < SPACE_SIZE; i++) {
    spaces[i] = ' ';
  }

  // Loop through each line of the input HTML
  while ((line = strtok(line, "\n")) != NULL) {
    // Check if the current line is a whitespace-only line
    if (strlen(line) == 0) {
      // If it is, skip it and move on to the next line
      continue;
    }

    // Otherwise, process the current line
    curr_line = line;

    // Find the first non-whitespace character in the line
    for (i = 0; isspace(line[i]); i++) ;

    // Count the number of consecutive whitespace characters
    j = 0;
    while (i < strlen(line) && isspace(line[i])) {
      j++;
      i++;
    }

    // Determine the number of tabs and spaces to add
    k = (j / TAB_SIZE) * TAB_SIZE;
    l = j % TAB_SIZE;

    // Add tabs and spaces to the line
    for (i = 0; i < k; i++) {
      if (i < TAB_SIZE) {
        prev_line = tabs[i];
      } else {
        prev_line = spaces[l - i];
      }
      curr_line = strcat(curr_line, prev_line);
    }

    // Add the remaining spaces
    for (; i < j; i++) {
      curr_line = strcat(curr_line, spaces[i]);
    }

    // Add the next line to the prev_line
    if (next_line != NULL) {
      prev_line = strcat(prev_line, "\n");
      prev_line = strcat(prev_line, next_line);
      next_line = NULL;
    }
  }

  // Return the beautified HTML
  printf("%s\n", curr_line);
}

int main() {
  char html[] = "<html><body>Hello World!<p>This is a <b>beautiful</b> paragraph.</p></body></html>";
  beautify(html);
  return 0;
}