//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: medieval
/*
 * Program: medieval_csv_reader.c
 * Author: @your_username
 * Description: A medieval-style CSV reader program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 64

int main(int argc, char *argv[]) {
  char line[MAX_LINE_LENGTH];
  char field[MAX_FIELD_LENGTH];
  int line_number = 0;

  // Open the CSV file
  FILE *file = fopen("medieval.csv", "r");
  if (!file) {
    printf("Error: Unable to open file\n");
    return 1;
  }

  // Read the first line
  if (!fgets(line, sizeof(line), file)) {
    printf("Error: Unable to read first line\n");
    return 1;
  }
  line_number++;

  // Parse the first line
  char *token = strtok(line, ",");
  while (token != NULL) {
    strcpy(field, token);
    printf("Field %d: %s\n", line_number, field);
    token = strtok(NULL, ",");
  }

  // Read and parse each subsequent line
  while (fgets(line, sizeof(line), file)) {
    line_number++;
    token = strtok(line, ",");
    while (token != NULL) {
      strcpy(field, token);
      printf("Field %d: %s\n", line_number, field);
      token = strtok(NULL, ",");
    }
  }

  // Close the file
  fclose(file);

  return 0;
}