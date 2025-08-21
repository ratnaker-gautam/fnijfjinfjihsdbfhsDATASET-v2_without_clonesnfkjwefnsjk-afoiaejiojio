//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

char *fields[MAX_NUM_FIELDS];
int num_fields;

void read_line(FILE *fp) {
  char line[MAX_LINE_LENGTH];
  fgets(line, MAX_LINE_LENGTH, fp);

  // Split the line into fields
  num_fields = 0;
  char *field = strtok(line, ",");
  while (field != NULL) {
    fields[num_fields] = field;
    num_fields++;
    field = strtok(NULL, ",");
  }
}

void print_fields() {
  for (int i = 0; i < num_fields; i++) {
    printf("%s", fields[i]);
    if (i < num_fields - 1) {
      printf(",");
    }
  }
  printf("\n");
}

int main() {
  // Open the CSV file
  FILE *fp = fopen("data.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Read the header line
  read_line(fp);

  // Read the data lines
  while (!feof(fp)) {
    read_line(fp);
    print_fields();
  }

  // Close the file
  fclose(fp);

  return EXIT_SUCCESS;
}