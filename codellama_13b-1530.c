//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold the data
struct Data {
  char name[20];
  int age;
  char gender;
  float height;
  float weight;
  char city[20];
};

// Define a function to print the data
void print_data(struct Data *data) {
  printf("Name: %s\n", data->name);
  printf("Age: %d\n", data->age);
  printf("Gender: %c\n", data->gender);
  printf("Height: %f\n", data->height);
  printf("Weight: %f\n", data->weight);
  printf("City: %s\n", data->city);
}

// Define a function to sort the data based on the age
void sort_data_by_age(struct Data *data, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = i + 1; j < n; j++) {
      if (data[i].age > data[j].age) {
        struct Data temp = data[i];
        data[i] = data[j];
        data[j] = temp;
      }
    }
  }
}

// Define a function to sort the data based on the city
void sort_data_by_city(struct Data *data, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = i + 1; j < n; j++) {
      if (strcmp(data[i].city, data[j].city) > 0) {
        struct Data temp = data[i];
        data[i] = data[j];
        data[j] = temp;
      }
    }
  }
}

int main() {
  // Define an array of structures
  struct Data data[10] = {
    {"John", 25, 'M', 6.0, 180.0, "New York"},
    {"Jane", 30, 'F', 5.5, 120.0, "London"},
    {"Bob", 35, 'M', 5.9, 170.0, "Paris"},
    {"Alice", 20, 'F', 5.5, 110.0, "Tokyo"},
    {"David", 25, 'M', 6.0, 180.0, "Beijing"},
    {"Emily", 30, 'F', 5.5, 120.0, "Sydney"},
    {"Michael", 35, 'M', 5.9, 170.0, "Moscow"},
    {"Sarah", 20, 'F', 5.5, 110.0, "Berlin"},
    {"Richard", 25, 'M', 6.0, 180.0, "Rio de Janeiro"},
    {"Lily", 30, 'F', 5.5, 120.0, "Los Angeles"}
  };

  // Sort the data based on the age
  sort_data_by_age(data, 10);

  // Print the sorted data
  printf("Data sorted by age:\n");
  for (int i = 0; i < 10; i++) {
    print_data(&data[i]);
  }

  // Sort the data based on the city
  sort_data_by_city(data, 10);

  // Print the sorted data
  printf("Data sorted by city:\n");
  for (int i = 0; i < 10; i++) {
    print_data(&data[i]);
  }

  return 0;
}