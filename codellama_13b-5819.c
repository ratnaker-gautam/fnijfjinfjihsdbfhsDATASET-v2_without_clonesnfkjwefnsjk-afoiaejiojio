//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: inquisitive
/*
 * C HTML Beautifier
 *
 * This program takes in an HTML file and outputs a beautified version of it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_FILE_NAME_LENGTH 100

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <input_file>\n", argv[0]);
    return 1;
  }

  FILE *input_file = fopen(argv[1], "r");
  if (!input_file) {
    printf("Failed to open input file\n");
    return 1;
  }

  FILE *output_file = fopen("output.html", "w");
  if (!output_file) {
    printf("Failed to open output file\n");
    fclose(input_file);
    return 1;
  }

  char line[MAX_LINE_LENGTH];
  int line_number = 0;
  int depth = 0;

  while (fgets(line, MAX_LINE_LENGTH, input_file)) {
    line_number++;

    if (line[0] == '<') {
      // Increase the depth
      depth++;
    } else if (line[0] == '>') {
      // Decrease the depth
      depth--;
    }

    // Add indentation based on the depth
    for (int i = 0; i < depth; i++) {
      fputs("  ", output_file);
    }

    // Write the line to the output file
    fputs(line, output_file);
  }

  fclose(input_file);
  fclose(output_file);

  return 0;
}