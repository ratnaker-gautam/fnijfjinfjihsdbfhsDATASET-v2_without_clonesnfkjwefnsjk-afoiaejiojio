//Code Llama-13B DATASET v1.0 Category: Syntax parsing ; Style: thoughtful
// C Syntax Parsing Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Parse command-line arguments
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Open file and read contents
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error opening file %s\n", argv[1]);
    return 1;
  }

  // Parse file contents
  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  while ((read = getline(&line, &len, fp)) != -1) {
    // Parse line contents
    char *token = strtok(line, " \t\n");
    while (token != NULL) {
      // Check for C syntax keywords
      if (strcmp(token, "if") == 0) {
        printf("if statement found\n");
      } else if (strcmp(token, "for") == 0) {
        printf("for statement found\n");
      } else if (strcmp(token, "while") == 0) {
        printf("while statement found\n");
      } else if (strcmp(token, "switch") == 0) {
        printf("switch statement found\n");
      } else if (strcmp(token, "case") == 0) {
        printf("case statement found\n");
      } else if (strcmp(token, "default") == 0) {
        printf("default statement found\n");
      }

      token = strtok(NULL, " \t\n");
    }
  }

  // Clean up
  fclose(fp);
  if (line)
    free(line);

  return 0;
}