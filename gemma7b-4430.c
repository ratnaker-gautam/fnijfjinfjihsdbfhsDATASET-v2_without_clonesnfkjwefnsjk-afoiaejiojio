//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

__attribute__((aligned(16))) struct Vector {
  double x;
  double y;
  double z;
};

__attribute__((aligned(16))) struct Matrix {
  double a[4][4];
};

void matvec_mul(struct Matrix *a, struct Vector *b, struct Vector *c) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 3; j++) {
      c->x = c->x + a->a[i][j] * b->x;
      c->y = c->y + a->a[i][j] * b->y;
      c->z = c->z + a->a[i][j] * b->z;
    }
  }
}

int main() {
  struct Matrix m;
  m.a[0][0] = 1.0;
  m.a[0][1] = 2.0;
  m.a[0][2] = 3.0;
  m.a[0][3] = 4.0;
  m.a[1][0] = 5.0;
  m.a[1][1] = 6.0;
  m.a[1][2] = 7.0;
  m.a[1][3] = 8.0;
  m.a[2][0] = 9.0;
  m.a[2][1] = 10.0;
  m.a[2][2] = 11.0;
  m.a[2][3] = 12.0;
  m.a[3][0] = 13.0;
  m.a[3][1] = 14.0;
  m.a[3][2] = 15.0;
  m.a[3][3] = 16.0;

  struct Vector v;
  v.x = 1.0;
  v.y = 2.0;
  v.z = 3.0;

  struct Vector c;
  matvec_mul(&m, &v, &c);

  printf("c.x = %.2lf\n", c.x);
  printf("c.y = %.2lf\n", c.y);
  printf("c.z = %.2lf\n", c.z);

  return 0;
}