//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define GRAVITY 9.81
#define DT 0.01

struct object {
  double mass;
  double radius;
  double x, y, z;
  double vx, vy, vz;
};

void update_object(struct object *obj) {
  obj->vx += (DT * GRAVITY) / obj->mass;
  obj->vy -= (DT * GRAVITY) / obj->mass;
  obj->x += DT * obj->vx;
  obj->y += DT * obj->vy;
}

void collide(struct object *obj1, struct object *obj2) {
  double dx = obj1->x - obj2->x;
  double dy = obj1->y - obj2->y;
  double dz = obj1->z - obj2->z;
  double r = obj1->radius + obj2->radius;
  if (dx*dx + dy*dy + dz*dz < r*r) {
    double m1 = obj1->mass;
    double m2 = obj2->mass;
    double v1x = obj1->vx;
    double v1y = obj1->vy;
    double v1z = obj1->vz;
    double v2x = obj2->vx;
    double v2y = obj2->vy;
    double v2z = obj2->vz;
    obj1->vx = (m1*v1x + m2*v2x) / (m1 + m2);
    obj1->vy = (m1*v1y + m2*v2y) / (m1 + m2);
    obj1->vz = (m1*v1z + m2*v2z) / (m1 + m2);
    obj2->vx = (m2*v2x + m1*v1x) / (m1 + m2);
    obj2->vy = (m2*v2y + m1*v1y) / (m1 + m2);
    obj2->vz = (m2*v2z + m1*v1z) / (m1 + m2);
  }
}

int main() {
  struct object ball1 = {1.0, 0.1, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0, 0.0};
  struct object ball2 = {1.0, 0.1, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0};

  for (int i = 0; i < 1000; i++) {
    update_object(&ball1);
    update_object(&ball2);
    collide(&ball1, &ball2);
  }

  printf("Ball 1: (%.2f, %.2f, %.2f)\n", ball1.x, ball1.y, ball1.z);
  printf("Ball 2: (%.2f, %.2f, %.2f)\n", ball2.x, ball2.y, ball2.z);

  return 0;
}