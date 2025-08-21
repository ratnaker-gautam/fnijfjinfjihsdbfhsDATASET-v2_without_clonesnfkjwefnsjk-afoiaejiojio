//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Prepare the CSV file contents.
  char csv_data[] = "name,age,city\n"
    "John Doe,30,New York\n"
    "Jane Doe,25,Los Angeles\n"
    "Peter Pan,12,Neverland\n";

  // Create a makeshift CSV parser.
  char *line = strdup(csv_data);
  char **columns = NULL;
  int column_count = 0;

  // Loop through the lines of the CSV file.
  while (line) {
    // Find the comma separators.
    char *comma = strchr(line, ',');
    if (comma) {
      // Allocate memory for each column.
      columns = realloc(columns, (column_count + 1) * sizeof(char *));
      columns[column_count++] = malloc(comma - line + 1);
      memcpy(columns[column_count - 1], line, comma - line);
      *comma = '\0';
    } else {
      // Last line, process the remaining data.
      columns = realloc(columns, (column_count + 1) * sizeof(char *));
      columns[column_count++] = malloc(strlen(line) + 1);
      memcpy(columns[column_count - 1], line, strlen(line) + 1);
    }

    // Move to the next line.
    line = strchr(line, '\n') ? strchr(line, '\n') + 1 : NULL;
  }

  // Print the results.
  for (int i = 0; i < column_count; i++) {
    printf("%s, ", columns[i]);
  }
  printf("\n");

  // Free the allocated memory.
  for (int i = 0; i < column_count; i++) {
    free(columns[i]);
  }
  free(columns);

  return 0;
}