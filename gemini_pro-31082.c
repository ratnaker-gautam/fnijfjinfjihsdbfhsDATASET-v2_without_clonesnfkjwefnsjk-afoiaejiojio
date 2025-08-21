//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a data point
typedef struct data_point {
  int age;
  char *occupation;
  double income;
} data_point;

// Function to read data from a CSV file
data_point *read_data(const char *filename, int *num_points) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening file: %s\n", filename);
    return NULL;
  }

  // Get the number of data points in the file
  char line[1024];
  int num_lines = 0;
  while (fgets(line, sizeof(line), fp)) {
    num_lines++;
  }
  rewind(fp);

  // Allocate memory for the data points
  data_point *data = malloc(sizeof(data_point) * num_lines);
  if (data == NULL) {
    fprintf(stderr, "Error allocating memory for data points\n");
    return NULL;
  }

  // Read the data points from the file
  int i = 0;
  while (fgets(line, sizeof(line), fp)) {
    // Split the line into fields
    char *fields[3];
    int num_fields = 0;
    char *field = strtok(line, ",");
    while (field != NULL) {
      fields[num_fields++] = field;
      field = strtok(NULL, ",");
    }

    // Convert the fields to the appropriate types
    data[i].age = atoi(fields[0]);
    data[i].occupation = strdup(fields[1]);
    data[i].income = atof(fields[2]);

    i++;
  }

  fclose(fp);

  *num_points = num_lines;
  return data;
}

// Function to free the memory allocated for the data points
void free_data(data_point *data, int num_points) {
  for (int i = 0; i < num_points; i++) {
    free(data[i].occupation);
  }
  free(data);
}

// Function to print the data points
void print_data(data_point *data, int num_points) {
  for (int i = 0; i < num_points; i++) {
    printf("Age: %d, Occupation: %s, Income: %f\n", data[i].age, data[i].occupation, data[i].income);
  }
}

// Main function
int main() {
  // Read the data from a CSV file
  int num_points;
  data_point *data = read_data("data.csv", &num_points);
  if (data == NULL) {
    return 1;
  }

  // Print the data
  print_data(data, num_points);

  // Free the memory allocated for the data
  free_data(data, num_points);

  return 0;
}