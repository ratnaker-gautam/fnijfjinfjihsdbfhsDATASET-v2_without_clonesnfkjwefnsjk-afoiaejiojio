//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in a CSV row
#define MAX_COLS 100

// Define the maximum length of a CSV field
#define MAX_FIELD_LEN 1000

// Define the delimiter used to separate fields in a CSV row
#define DELIMITER ','

// Define the character used to quote fields in a CSV row
#define QUOTE '"'

// Read a CSV file and print its contents
int main(int argc, char *argv[]) {
  // Check if the user has provided a filename
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Open the CSV file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  // Read the header row
  char line[MAX_FIELD_LEN];
  if (fgets(line, MAX_FIELD_LEN, fp) == NULL) {
    perror("Error reading header row");
    fclose(fp);
    return 1;
  }

  // Print the header row
  printf("%s", line);

  // Read the data rows
  while (fgets(line, MAX_FIELD_LEN, fp) != NULL) {
    // Parse the CSV row
    char *fields[MAX_COLS];
    int num_fields = 0;
    char *field_start = line;
    char *field_end;
    while ((field_end = strchr(field_start, DELIMITER)) != NULL) {
      *field_end = '\0';
      fields[num_fields++] = field_start;
      field_start = field_end + 1;
    }
    fields[num_fields++] = field_start;

    // Print the CSV row
    for (int i = 0; i < num_fields; i++) {
      printf("%s", fields[i]);
      if (i < num_fields - 1) {
        printf(",");
      }
    }
    printf("\n");
  }

  // Close the CSV file
  fclose(fp);

  return 0;
}