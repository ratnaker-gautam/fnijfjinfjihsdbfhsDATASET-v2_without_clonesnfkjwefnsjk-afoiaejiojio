//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DATA 1000
#define MAX_FEATURES 10

struct Data {
  int id;
  double x[MAX_FEATURES];
  double y;
};

struct DataSet {
  int size;
  struct Data data[MAX_DATA];
};

void print_data(struct Data data) {
  printf("ID: %d\n", data.id);
  for (int i = 0; i < MAX_FEATURES; i++) {
    printf("Feature %d: %f\n", i, data.x[i]);
  }
  printf("Label: %f\n", data.y);
}

void print_data_set(struct DataSet data_set) {
  for (int i = 0; i < data_set.size; i++) {
    print_data(data_set.data[i]);
  }
}

int main() {
  struct DataSet data_set = {
    .size = 3,
    .data = {
      {
        .id = 1,
        .x = {1.0, 2.0, 3.0},
        .y = 10.0
      },
      {
        .id = 2,
        .x = {4.0, 5.0, 6.0},
        .y = 20.0
      },
      {
        .id = 3,
        .x = {7.0, 8.0, 9.0},
        .y = 30.0
      }
    }
  };

  print_data_set(data_set);

  return 0;
}