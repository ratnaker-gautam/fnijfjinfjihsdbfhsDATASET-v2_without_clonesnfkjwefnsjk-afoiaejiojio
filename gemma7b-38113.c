//Gemma-7B DATASET v1.0 Category: Memory management ; Style: shape shifting
#include <stdlib.h>
#include <stdio.h>

#define MAX_SIZE 10

typedef struct Shape {
  int size;
  void *data;
} Shape;

void Shape_init(Shape *shape, int size) {
  shape->size = size;
  shape->data = malloc(size);
}

void Shape_free(Shape *shape) {
  free(shape->data);
  shape->size = 0;
  shape->data = NULL;
}

void Shape_set(Shape *shape, void *data, int offset, int length) {
  if (shape->size < length) {
    Shape_grow(shape, length);
  }
  memcpy((char *)shape->data + offset, data, length);
}

void Shape_get(Shape *shape, void *data, int offset, int length) {
  memcpy(data, (char *)shape->data + offset, length);
}

void Shape_grow(Shape *shape, int new_size) {
  void *new_data = malloc(new_size);
  memcpy(new_data, shape->data, shape->size);
  free(shape->data);
  shape->size = new_size;
  shape->data = new_data;
}

int main() {
  Shape *shape = NULL;
  Shape_init(shape, MAX_SIZE);

  // Set data
  int data[] = {1, 2, 3, 4, 5};
  Shape_set(shape, data, 0, 5);

  // Get data
  int retrieved_data[MAX_SIZE];
  Shape_get(shape, retrieved_data, 0, 5);

  // Print data
  for (int i = 0; i < 5; i++) {
    printf("%d ", retrieved_data[i]);
  }

  // Free shape
  Shape_free(shape);

  return 0;
}