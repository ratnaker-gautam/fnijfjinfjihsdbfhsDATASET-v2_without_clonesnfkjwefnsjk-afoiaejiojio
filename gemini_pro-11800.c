//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main() {
  // Read in the data from a file
  FILE *fp = fopen("data.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Get the number of rows and columns in the data
  int num_rows = 0;
  int num_cols = 0;
  char line[1024];
  while (fgets(line, sizeof(line), fp)) {
    num_rows++;
    char *ptr = strtok(line, ",");
    while (ptr != NULL) {
      num_cols++;
      ptr = strtok(NULL, ",");
    }
  }
  fclose(fp);

  // Allocate memory for the data
  double **data = malloc(num_rows * sizeof(double *));
  for (int i = 0; i < num_rows; i++) {
    data[i] = malloc(num_cols * sizeof(double));
  }

  // Read in the data from the file again and store it in the array
  fp = fopen("data.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }
  int row = 0;
  int col = 0;
  while (fgets(line, sizeof(line), fp)) {
    char *ptr = strtok(line, ",");
    while (ptr != NULL) {
      data[row][col] = atof(ptr);
      col++;
      ptr = strtok(NULL, ",");
    }
    row++;
    col = 0;
  }
  fclose(fp);

  // Calculate the mean of each column
  double *mean = malloc(num_cols * sizeof(double));
  for (int i = 0; i < num_cols; i++) {
    double sum = 0;
    for (int j = 0; j < num_rows; j++) {
      sum += data[j][i];
    }
    mean[i] = sum / num_rows;
  }

  // Calculate the standard deviation of each column
  double *sd = malloc(num_cols * sizeof(double));
  for (int i = 0; i < num_cols; i++) {
    double sum = 0;
    for (int j = 0; j < num_rows; j++) {
      sum += pow(data[j][i] - mean[i], 2);
    }
    sd[i] = sqrt(sum / (num_rows - 1));
  }

  // Print the mean and standard deviation of each column
  printf("Mean:\n");
  for (int i = 0; i < num_cols; i++) {
    printf("%f ", mean[i]);
  }
  printf("\n");

  printf("Standard deviation:\n");
  for (int i = 0; i < num_cols; i++) {
    printf("%f ", sd[i]);
  }
  printf("\n");

  // Free the memory allocated for the data
  for (int i = 0; i < num_rows; i++) {
    free(data[i]);
  }
  free(data);
  free(mean);
  free(sd);

  return EXIT_SUCCESS;
}