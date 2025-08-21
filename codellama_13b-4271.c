//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: scalable
// fitness_tracker.c

#include <stdio.h>
#include <stdlib.h>

#define MAX_DATA_POINTS 1000

struct fitness_data {
  int date;
  float weight;
  float height;
  float bmi;
  float body_fat;
};

struct fitness_data data[MAX_DATA_POINTS];
int data_points = 0;

void add_data_point(int date, float weight, float height, float bmi, float body_fat) {
  data[data_points].date = date;
  data[data_points].weight = weight;
  data[data_points].height = height;
  data[data_points].bmi = bmi;
  data[data_points].body_fat = body_fat;
  data_points++;
}

void calculate_bmi() {
  for (int i = 0; i < data_points; i++) {
    data[i].bmi = data[i].weight / (data[i].height * data[i].height);
  }
}

void calculate_body_fat() {
  for (int i = 0; i < data_points; i++) {
    data[i].body_fat = 100 * (data[i].weight - data[i].bmi * data[i].height * data[i].height) / data[i].weight;
  }
}

void print_data_points() {
  for (int i = 0; i < data_points; i++) {
    printf("Date: %d, Weight: %.2f, Height: %.2f, BMI: %.2f, Body Fat: %.2f\n",
      data[i].date, data[i].weight, data[i].height, data[i].bmi, data[i].body_fat);
  }
}

int main() {
  add_data_point(20220301, 75.5, 1.75, 0, 0);
  add_data_point(20220315, 76.5, 1.76, 0, 0);
  add_data_point(20220325, 77.5, 1.77, 0, 0);
  calculate_bmi();
  calculate_body_fat();
  print_data_points();
  return 0;
}