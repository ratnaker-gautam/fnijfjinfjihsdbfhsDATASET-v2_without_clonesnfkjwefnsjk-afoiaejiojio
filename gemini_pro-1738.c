//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Open the CSV file
  FILE *file = fopen("data.csv", "r");
  if (file == NULL) {
    printf("Error opening file\n");
    return EXIT_FAILURE;
  }

  // Read the header line
  char line[1024];
  if (fgets(line, sizeof(line), file) == NULL) {
    printf("Error reading header line\n");
    return EXIT_FAILURE;
  }

  // Parse the header line
  char *fields[10];
  int num_fields = 0;
  char *field = strtok(line, ",");
  while (field) {
    fields[num_fields++] = field;
    field = strtok(NULL, ",");
  }

  // Read the data lines
  while (fgets(line, sizeof(line), file)) {
    // Parse the data line
    int values[10];
    int num_values = 0;
    field = strtok(line, ",");
    while (field) {
      values[num_values++] = atoi(field);
      field = strtok(NULL, ",");
    }

    // Print the data line
    printf("Line: ");
    for (int i = 0; i < num_values; i++) {
      printf("%d ", values[i]);
    }
    printf("\n");
  }

  // Close the file
  fclose(file);

  return EXIT_SUCCESS;
}