//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4
#define SPACE_SIZE 2

void html_beautify(char *input) {
  int i, j, k;
  char *temp;
  char tab[TAB_SIZE];
  char space[SPACE_SIZE];

  // Initialize tab and space arrays
  for (i = 0; i < TAB_SIZE; i++) {
    tab[i] = '\t';
  }
  for (i = 0; i < SPACE_SIZE; i++) {
    space[i] = ' ';
  }

  // Replace tabs with spaces
  for (i = 0; i < strlen(input); i++) {
    if (input[i] == '\t') {
      temp = &input[i];
      do {
        *temp = space[(*temp - '\t') % SPACE_SIZE];
      } while ((*temp++) != '\0');
    }
  }

  // Remove consecutive spaces
  for (i = 0; i < strlen(input); i++) {
    if (input[i] == ' ') {
      j = i + 1;
      while (j < strlen(input) && input[j] == ' ') {
        j++;
      }
      input[i] = '\0';
      memmove(input + i, input + j, strlen(input + j) + 1);
    }
  }

  // Add line breaks
  for (i = 0; i < strlen(input); i++) {
    if (input[i] == '<') {
      j = i + 1;
      while (j < strlen(input) && input[j] != '>') {
        j++;
      }
      k = j - 1;
      if (k > i) {
        input[i] = '\n';
        memmove(input + i + 1, input + j + 1, strlen(input + j + 1) + 1);
      }
    }
  }

  // Print the beautified HTML
  printf("%s\n", input);
}

int main() {
  char input[] = "<html><body>This is a sample HTML code.</body></html>";
  html_beautify(input);
  return 0;
}