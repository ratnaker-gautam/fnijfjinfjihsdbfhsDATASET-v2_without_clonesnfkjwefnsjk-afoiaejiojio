//Code Llama-13B DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double x, y, z;
} Vector3D;

typedef struct {
  double mass;
  Vector3D position, velocity, acceleration;
} Particle;

void update_particle(Particle *p, double dt) {
  p->velocity.x += p->acceleration.x * dt;
  p->velocity.y += p->acceleration.y * dt;
  p->velocity.z += p->acceleration.z * dt;
  p->position.x += p->velocity.x * dt;
  p->position.y += p->velocity.y * dt;
  p->position.z += p->velocity.z * dt;
}

void apply_force(Particle *p, Vector3D force) {
  p->acceleration.x += force.x / p->mass;
  p->acceleration.y += force.y / p->mass;
  p->acceleration.z += force.z / p->mass;
}

int main() {
  Particle p;
  p.mass = 1.0;
  p.position.x = 0.0;
  p.position.y = 0.0;
  p.position.z = 0.0;
  p.velocity.x = 0.0;
  p.velocity.y = 0.0;
  p.velocity.z = 0.0;
  p.acceleration.x = 0.0;
  p.acceleration.y = 0.0;
  p.acceleration.z = 0.0;

  Vector3D force;
  force.x = 0.0;
  force.y = 0.0;
  force.z = -9.8;
  apply_force(&p, force);

  double t = 0.0;
  double dt = 0.01;
  while (t < 10.0) {
    update_particle(&p, dt);
    t += dt;
    printf("t = %lf, x = %lf, y = %lf, z = %lf\n", t, p.position.x, p.position.y, p.position.z);
  }

  return 0;
}