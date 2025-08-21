//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a data point
typedef struct {
  double x;
  double y;
} data_point;

// Define the function to compare two data points
int compare_data_points(const void *a, const void *b) {
  const data_point *p1 = (const data_point *)a;
  const data_point *p2 = (const data_point *)b;

  if (p1->x < p2->x) {
    return -1;
  } else if (p1->x > p2->x) {
    return 1;
  } else {
    return 0;
  }
}

// Define the function to search for a data point in an array
data_point *search_data_point(const data_point *data, size_t size, double x) {
  // Perform a binary search for the data point
  size_t low = 0;
  size_t high = size - 1;
  while (low <= high) {
    size_t mid = (low + high) / 2;
    if (data[mid].x == x) {
      return &data[mid];
    } else if (data[mid].x < x) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  // Return NULL if the data point was not found
  return NULL;
}

// Define the main function
int main() {
  // Create an array of data points
  data_point data[] = {
    {1.0, 2.0},
    {3.0, 4.0},
    {5.0, 6.0},
    {7.0, 8.0},
    {9.0, 10.0}
  };

  // Sort the array of data points
  qsort(data, sizeof(data) / sizeof(data[0]), sizeof(data[0]), compare_data_points);

  // Search for a data point in the array
  double x = 5.0;
  data_point *result = search_data_point(data, sizeof(data) / sizeof(data[0]), x);

  // Print the result
  if (result != NULL) {
    printf("Found data point: (%.1f, %.1f)\n", result->x, result->y);
  } else {
    printf("Data point not found\n");
  }

  return 0;
}