//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the data structure for a data point
typedef struct data_point {
  int age;
  int height;
  int weight;
  int income;
  int education;
} data_point;

// Define the data set
data_point data_set[] = {
  { 20, 170, 70, 20000, 12 },
  { 25, 180, 80, 30000, 14 },
  { 30, 190, 90, 40000, 16 },
  { 35, 200, 100, 50000, 18 },
  { 40, 210, 110, 60000, 20 },
};

// Define the number of data points
#define NUM_DATA_POINTS 5

// Define the number of features
#define NUM_FEATURES 5

// Define the function to print a data point
void print_data_point(data_point point) {
  printf("Age: %d\n", point.age);
  printf("Height: %d\n", point.height);
  printf("Weight: %d\n", point.weight);
  printf("Income: %d\n", point.income);
  printf("Education: %d\n", point.education);
}

// Define the main function
int main() {
  // Print the data set
  for (int i = 0; i < NUM_DATA_POINTS; i++) {
    print_data_point(data_set[i]);
    printf("\n");
  }

  // Find the average age, height, weight, income, and education
  int sum_age = 0;
  int sum_height = 0;
  int sum_weight = 0;
  int sum_income = 0;
  int sum_education = 0;
  for (int i = 0; i < NUM_DATA_POINTS; i++) {
    sum_age += data_set[i].age;
    sum_height += data_set[i].height;
    sum_weight += data_set[i].weight;
    sum_income += data_set[i].income;
    sum_education += data_set[i].education;
  }
  float avg_age = (float) sum_age / NUM_DATA_POINTS;
  float avg_height = (float) sum_height / NUM_DATA_POINTS;
  float avg_weight = (float) sum_weight / NUM_DATA_POINTS;
  float avg_income = (float) sum_income / NUM_DATA_POINTS;
  float avg_education = (float) sum_education / NUM_DATA_POINTS;

  // Print the average age, height, weight, income, and education
  printf("Average age: %.2f\n", avg_age);
  printf("Average height: %.2f\n", avg_height);
  printf("Average weight: %.2f\n", avg_weight);
  printf("Average income: %.2f\n", avg_income);
  printf("Average education: %.2f\n", avg_education);

  return 0;
}