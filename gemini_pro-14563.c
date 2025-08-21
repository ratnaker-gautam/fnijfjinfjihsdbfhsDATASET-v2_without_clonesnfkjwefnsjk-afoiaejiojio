//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple CSV reader.
//
// This program reads a CSV file and prints the contents of each line.
//
// The CSV file must be in the following format:
//
// field1,field2,field3
// ...
//
// Each line of the CSV file must contain the same number of fields.

int main(int argc, char *argv[]) {
  // Check if the user has provided a filename.

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the CSV file.

  FILE *fp = fopen(argv[1], "r");

  if (fp == NULL) {
    fprintf(stderr, "Error opening file: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Read the header line.

  char line[1024];

  if (fgets(line, sizeof(line), fp) == NULL) {
    fprintf(stderr, "Error reading header line from file: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Parse the header line.

  char *fields[10];
  int num_fields = 0;

  char *field = strtok(line, ",");

  while (field != NULL) {
    fields[num_fields++] = field;
    field = strtok(NULL, ",");
  }

  // Print the header line.

  printf("**Line 1**\n");

  for (int i = 0; i < num_fields; i++) {
    printf("%s\n", fields[i]);
  }

  // Read the remaining lines of the CSV file.

  int line_num = 2;

  while (fgets(line, sizeof(line), fp) != NULL) {
    // Parse the line.

    char *fields[10];
    int num_fields = 0;

    char *field = strtok(line, ",");

    while (field != NULL) {
      fields[num_fields++] = field;
      field = strtok(NULL, ",");
    }

    // Print the line.

    printf("**Line %d**\n", line_num++);

    for (int i = 0; i < num_fields; i++) {
      printf("%s\n", fields[i]);
    }
  }

  // Close the CSV file.

  fclose(fp);

  return EXIT_SUCCESS;
}