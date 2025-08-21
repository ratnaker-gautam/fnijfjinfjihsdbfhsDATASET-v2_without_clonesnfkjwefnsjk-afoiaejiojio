//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Ada Lovelace
// Ada Lovelace's Analytical Engine inspired CSV Reader in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a CSV file and store the data in a 2D array
int readCSV(char *filename, char ***data, int *numRows, int *numCols) {
  // Open the CSV file
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Get the number of rows and columns in the CSV file
  int lineCount = 0;
  int maxCols = 0;
  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    lineCount++;
    int colCount = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
      colCount++;
      token = strtok(NULL, ",");
    }
    if (colCount > maxCols) {
      maxCols = colCount;
    }
  }

  // Allocate memory for the 2D array
  *numRows = lineCount;
  *numCols = maxCols;
  *data = (char **)malloc(*numRows * sizeof(char *));
  for (int i = 0; i < *numRows; i++) {
    (*data)[i] = (char *)malloc(*numCols * sizeof(char));
  }

  // Read the CSV file data into the 2D array
  rewind(fp);
  int row = 0;
  int col = 0;
  while (fgets(line, sizeof(line), fp) != NULL) {
    col = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
      strcpy((*data)[row][col], token);
      col++;
      token = strtok(NULL, ",");
    }
    row++;
  }

  // Close the CSV file
  fclose(fp);

  return 0;
}

// Function to print the 2D array
void printArray(char ***data, int numRows, int numCols) {
  for (int i = 0; i < numRows; i++) {
    for (int j = 0; j < numCols; j++) {
      printf("%s ", (*data)[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Declare the 2D array
  char **data;

  // Read the CSV file
  int numRows, numCols;
  int status = readCSV("data.csv", &data, &numRows, &numCols);
  if (status != 0) {
    return -1;
  }

  // Print the 2D array
  printf("CSV Data:\n");
  printArray(&data, numRows, numCols);

  // Free the memory allocated for the 2D array
  for (int i = 0; i < numRows; i++) {
    free(data[i]);
  }
  free(data);

  return 0;
}