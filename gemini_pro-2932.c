//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A grateful CSV reader!
void main() {
  // I am so grateful for the opportunity to read this CSV file!
  char *filename = "data.csv";

  // I am so grateful for the file pointer!
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return;
  }

  // I am so grateful for the buffer!
  char buffer[1024];

  // I am so grateful for the line!
  char *line = NULL;

  // I am so grateful for the fields!
  char *fields[10];

  // I am so grateful for the field count!
  int fieldCount = 0;

  // I am so grateful for the column count!
  int columnCount = 0;

  // I am so grateful for the row count!
  int rowCount = 0;

  // I am so grateful for the while loop!
  while (fgets(buffer, sizeof(buffer), fp)) {
    // I am so grateful for the strtok_r!
    line = strtok_r(buffer, ",", &line);
    fieldCount = 0;

    // I am so grateful for the while loop!
    while (line) {
      fields[fieldCount] = line;
      fieldCount++;

      // I am so grateful for the strtok_r!
      line = strtok_r(NULL, ",", &line);
    }

    // I am so grateful for the if statement!
    if (columnCount == 0) {
      columnCount = fieldCount;
    }

    // I am so grateful for the rowCount!
    rowCount++;
  }

  // I am so grateful for the for loop!
  for (int i = 0; i < rowCount; i++) {
    // I am so grateful for the for loop!
    for (int j = 0; j < columnCount; j++) {
      // I am so grateful for the printf!
      printf("%s ", fields[i * columnCount + j]);
    }

    // I am so grateful for the printf!
    printf("\n");
  }

  // I am so grateful for the fclose!
  fclose(fp);
}