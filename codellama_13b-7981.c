//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11
#define PI 3.14159

typedef struct {
  double x, y, z;
} vector_t;

typedef struct {
  double mass;
  vector_t pos;
  vector_t vel;
} body_t;

void print_vector(vector_t v) {
  printf("(%f, %f, %f)\n", v.x, v.y, v.z);
}

void print_body(body_t b) {
  printf("Mass: %f\n", b.mass);
  printf("Position: ");
  print_vector(b.pos);
  printf("Velocity: ");
  print_vector(b.vel);
}

double distance(vector_t v1, vector_t v2) {
  return sqrt((v1.x - v2.x) * (v1.x - v2.x) + (v1.y - v2.y) * (v1.y - v2.y) + (v1.z - v2.z) * (v1.z - v2.z));
}

double acceleration(body_t b1, body_t b2) {
  double r = distance(b1.pos, b2.pos);
  return G * b1.mass * b2.mass / (r * r);
}

void update_velocity(body_t b1, body_t b2) {
  double a = acceleration(b1, b2);
  double dt = 0.01;
  b1.vel.x += a * (b2.pos.x - b1.pos.x) * dt;
  b1.vel.y += a * (b2.pos.y - b1.pos.y) * dt;
  b1.vel.z += a * (b2.pos.z - b1.pos.z) * dt;
}

void update_position(body_t b1, body_t b2) {
  double dt = 0.01;
  b1.pos.x += b1.vel.x * dt;
  b1.pos.y += b1.vel.y * dt;
  b1.pos.z += b1.vel.z * dt;
}

void simulate(body_t *bodies, int n, double t) {
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      update_velocity(bodies[i], bodies[j]);
      update_position(bodies[i], bodies[j]);
    }
  }
  printf("Time: %f\n", t);
  for (int i = 0; i < n; i++) {
    print_body(bodies[i]);
  }
}

int main() {
  body_t bodies[3] = {
    {1.0, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
    {2.0, {1.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
    {3.0, {0.0, 1.0, 0.0}, {0.0, 0.0, 0.0}}
  };
  simulate(bodies, 3, 10.0);
  return 0;
}