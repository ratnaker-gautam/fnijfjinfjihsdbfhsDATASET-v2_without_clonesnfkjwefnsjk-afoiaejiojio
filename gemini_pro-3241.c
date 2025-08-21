//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening file %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  char line[MAX_LINE_LENGTH];
  int line_number = 0;
  while (fgets(line, sizeof(line), file) != NULL) {
    line_number++;

    int i = 0;
    int indent_level = 0;
    while (line[i] != '\0') {
      if (line[i] == ' ' || line[i] == '\t') {
        // Indentation
        indent_level++;
      } else if (line[i] == '<') {
        // Start of a tag
        printf("%*s%s", indent_level * 2, "", line + i);
        while (line[i] != '\0' && line[i] != '>') {
          i++;
        }
        if (line[i] == '>') {
          printf(">\n");
          i++;
        }
      } else if (line[i] == '>') {
        // End of a tag
        printf("%*s%s", indent_level * 2, "", line + i);
        i++;
        while (line[i] != '\0' && line[i] != '<') {
          i++;
        }
        if (line[i] == '<') {
          printf("\n");
        }
      } else {
        // Text
        printf("%*s%s", indent_level * 2, "", line + i);
        while (line[i] != '\0' && line[i] != '<' && line[i] != '>') {
          i++;
        }
      }
    }
  }

  fclose(file);
  return EXIT_SUCCESS;
}