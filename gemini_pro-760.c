//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_PARTICLES 1000

typedef struct particle {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} particle_t;

pthread_mutex_t lock;
particle_t particles[NUM_PARTICLES];

void* thread_func(void* arg) {
  int tid = (int)arg;
  for (int i = tid * NUM_PARTICLES / NUM_THREADS; i < (tid + 1) * NUM_PARTICLES / NUM_THREADS; i++) {
    pthread_mutex_lock(&lock);
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < NUM_PARTICLES; j++) {
      if (i == j) continue;
      double dx = particles[i].x - particles[j].x;
      double dy = particles[i].y - particles[j].y;
      double dz = particles[i].z - particles[j].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = particles[i].mass * particles[j].mass / (r * r * r);
      fx += f * dx / r;
      fy += f * dy / r;
      fz += f * dz / r;
    }
    particles[i].vx += fx * 0.001;
    particles[i].vy += fy * 0.001;
    particles[i].vz += fz * 0.001;
    pthread_mutex_unlock(&lock);
  }
  return NULL;
}

int main() {
  pthread_t threads[NUM_THREADS];

  pthread_mutex_init(&lock, NULL);
  for (int i = 0; i < NUM_PARTICLES; i++) {
    particles[i].mass = 1.0;
    particles[i].x = (double)rand() / RAND_MAX;
    particles[i].y = (double)rand() / RAND_MAX;
    particles[i].z = (double)rand() / RAND_MAX;
    particles[i].vx = 0.0;
    particles[i].vy = 0.0;
    particles[i].vz = 0.0;
  }

  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_func, (void*)i);
  }
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  for (int i = 0; i < NUM_PARTICLES; i++) {
    printf("Particle %d: (%.3f, %.3f, %.3f)\n", i, particles[i].x, particles[i].y, particles[i].z);
  }

  pthread_mutex_destroy(&lock);
  return 0;
}