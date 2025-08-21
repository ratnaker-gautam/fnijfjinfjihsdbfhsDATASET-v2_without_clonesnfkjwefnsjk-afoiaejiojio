//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
  int age;
  char *gender;
  char *marital_status;
  char *education;
  char *occupation;
  char *income;
  char *loan;
} data_point;

int main() {
  // Load data from a CSV file
  FILE *fp = fopen("data.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Count the number of data points
  int num_data_points = 0;
  char line[1024];
  while (fgets(line, sizeof(line), fp)) {
    num_data_points++;
  }
  fclose(fp);

  // Allocate memory for the data points
  data_point *data_points = malloc(sizeof(data_point) * num_data_points);
  if (data_points == NULL) {
    perror("Error allocating memory");
    return EXIT_FAILURE;
  }

  // Read the data points from the CSV file
  fp = fopen("data.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }
  int i = 0;
  while (fgets(line, sizeof(line), fp)) {
    char *age = strtok(line, ",");
    char *gender = strtok(NULL, ",");
    char *marital_status = strtok(NULL, ",");
    char *education = strtok(NULL, ",");
    char *occupation = strtok(NULL, ",");
    char *income = strtok(NULL, ",");
    char *loan = strtok(NULL, ",");

    data_points[i].age = atoi(age);
    data_points[i].gender = strdup(gender);
    data_points[i].marital_status = strdup(marital_status);
    data_points[i].education = strdup(education);
    data_points[i].occupation = strdup(occupation);
    data_points[i].income = strdup(income);
    data_points[i].loan = strdup(loan);

    i++;
  }
  fclose(fp);

  // Print the data points
  for (i = 0; i < num_data_points; i++) {
    printf("%d, %s, %s, %s, %s, %s, %s\n", data_points[i].age, data_points[i].gender, data_points[i].marital_status, data_points[i].education, data_points[i].occupation, data_points[i].income, data_points[i].loan);
  }

  // Free the allocated memory
  for (i = 0; i < num_data_points; i++) {
    free(data_points[i].gender);
    free(data_points[i].marital_status);
    free(data_points[i].education);
    free(data_points[i].occupation);
    free(data_points[i].income);
    free(data_points[i].loan);
  }
  free(data_points);

  return EXIT_SUCCESS;
}