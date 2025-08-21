//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

typedef struct Vector {
  double x;
  double y;
  double z;
} Vector;

Vector vector_add(Vector a, Vector b) {
  Vector c;
  c.x = a.x + b.x;
  c.y = a.y + b.y;
  c.z = a.z + b.z;
  return c;
}

Vector vector_sub(Vector a, Vector b) {
  Vector c;
  c.x = a.x - b.x;
  c.y = a.y - b.y;
  c.z = a.z - b.z;
  return c;
}

Vector vector_mul(Vector a, double b) {
  Vector c;
  c.x = a.x * b;
  c.y = a.y * b;
  c.z = a.z * b;
  return c;
}

double vector_dot(Vector a, Vector b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

void vector_print(Vector a) {
  printf("Vector: (%f, %f, %f)\n", a.x, a.y, a.z);
}

int main() {
  Vector a;
  a.x = 5.0;
  a.y = 10.0;
  a.z = 15.0;

  Vector b;
  b.x = 2.0;
  b.y = 3.0;
  b.z = 4.0;

  Vector c;
  c = vector_add(a, b);

  vector_print(c);

  Vector d;
  d = vector_sub(a, b);

  vector_print(d);

  Vector e;
  e = vector_mul(a, 2.0);

  vector_print(e);

  double f;
  f = vector_dot(a, d);

  printf("Dot product: %f\n", f);

  return 0;
}