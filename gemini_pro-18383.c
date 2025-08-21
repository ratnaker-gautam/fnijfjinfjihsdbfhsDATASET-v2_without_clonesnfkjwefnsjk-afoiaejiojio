//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double x, y;
} vector_t;

typedef struct {
  double mass;
  vector_t position;
  vector_t velocity;
  vector_t force;
} particle_t;

void calculate_force(particle_t *p1, particle_t *p2) {
  double dx = p2->position.x - p1->position.x;
  double dy = p2->position.y - p1->position.y;
  double distance = sqrt(dx * dx + dy * dy);
  double force = (p1->mass * p2->mass) / (distance * distance);
  double angle = atan2(dy, dx);
  p1->force.x -= force * cos(angle);
  p1->force.y -= force * sin(angle);
  p2->force.x += force * cos(angle);
  p2->force.y += force * sin(angle);
}

void update_particle(particle_t *p, double dt) {
  p->velocity.x += p->force.x / p->mass * dt;
  p->velocity.y += p->force.y / p->mass * dt;
  p->position.x += p->velocity.x * dt;
  p->position.y += p->velocity.y * dt;
}

int main(void) {
  const int num_particles = 1000;
  particle_t particles[num_particles];
  for (int i = 0; i < num_particles; i++) {
    particles[i].mass = 1.0;
    particles[i].position.x = (rand() / (RAND_MAX + 1.0)) * 100.0;
    particles[i].position.y = (rand() / (RAND_MAX + 1.0)) * 100.0;
    particles[i].velocity.x = (rand() / (RAND_MAX + 1.0)) * 10.0;
    particles[i].velocity.y = (rand() / (RAND_MAX + 1.0)) * 10.0;
    particles[i].force.x = 0.0;
    particles[i].force.y = 0.0;
  }

  const double dt = 0.01;
  for (int step = 0; step < 10000; step++) {
    for (int i = 0; i < num_particles; i++) {
      for (int j = i + 1; j < num_particles; j++) {
        calculate_force(&particles[i], &particles[j]);
      }
    }

    for (int i = 0; i < num_particles; i++) {
      update_particle(&particles[i], dt);
    }

    // Draw the particles
    for (int i = 0; i < num_particles; i++) {
      printf("%f %f\n", particles[i].position.x, particles[i].position.y);
    }
    printf("\n");
  }

  return 0;
}