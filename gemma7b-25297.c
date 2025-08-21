//Gemma-7B DATASET v1.0 Category: Data mining ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a function to read data from a file
void readData(char *filename, int **arr, int *size) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Count the number of lines in the file
  int lines = 0;
  char line[1024];
  while (fgets(line, 1024, fp) != NULL) {
    lines++;
  }

  // Allocate memory for the array
  *arr = (int *)malloc(lines * sizeof(int));

  // Read the data from the file and store it in the array
  rewind(fp);
  lines = 0;
  while (fgets(line, 1024, fp) != NULL) {
    (*arr)[lines] = atoi(line);
    lines++;
  }

  // Close the file
  fclose(fp);

  // Return the size of the array
  *size = lines;
}

int main() {
  // Read data from a file
  int *arr;
  int size;
  readData("data.txt", &arr, &size);

  // Print the array
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }

  // Free the memory
  free(arr);

  return 0;
}