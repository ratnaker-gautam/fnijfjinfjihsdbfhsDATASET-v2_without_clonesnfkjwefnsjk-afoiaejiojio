//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

#define pi M_PI

typedef struct { double x, y; } point_t;

void rotate_point(point_t *p, double angle_rad) {
  double x_new = p->x * cos(angle_rad) - p->y * sin(angle_rad);
  double y_new = p->x * sin(angle_rad) + p->y * cos(angle_rad);
  p->x = x_new;
  p->y = y_new;
}

void scale_point(point_t *p, double factor) {
  p->x *= factor;
  p->y *= factor;
}

void reflect_point_x(point_t *p) {
  p->x = -p->x;
}

void reflect_point_y(point_t *p) {
  p->y = -p->y;
}

void translate_point(point_t *p, double dx, double dy) {
  p->x += dx;
  p->y += dy;
}

void print_point(point_t p) {
  printf("(%lf, %lf)\n", p.x, p.y);
}

int main() {
  point_t p = { 3, 4 };
  double angle = 45 * pi / 180;
  double scale_factor = 2;
  rotate_point(&p, angle);
  scale_point(&p, scale_factor);
  print_point(p);
  reflect_point_x(&p);
  print_point(p);
  reflect_point_y(&p);
  print_point(p);
  translate_point(&p, 5, 7);
  print_point(p);
  return 0;
}