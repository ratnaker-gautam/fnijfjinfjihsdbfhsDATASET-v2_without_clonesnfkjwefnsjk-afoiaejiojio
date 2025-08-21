//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Donald Knuth
/* File: particles.c
 *
 * This program simulates the motion of N particles in 2D space using
 * Verlet integration. The particles are subject to constant
 * gravitational forces acting between them.
 *
 * Compilation: gcc -o particles particles.c
 */

#define MAX_PARTICLES 100

/* Particle structure. */
typedef struct particle {
  double x, y, vx, vy; /* Position and velocity. */
  double m;           /* Mass. */
} Particle;

/* Initialize particle. */
void init_particle(Particle *p, double x, double y, double m) {
  p->x = x;
  p->y = y;
  p->vx = 0.0;
  p->vy = 0.0;
  p->m = m;
}

/* Compute gravitational force between two particles. */
void grav_force(const Particle *p1, const Particle *p2, double *fx, double *fy) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy);
  double g = 0.01; /* Gravity constant. */

  *fx = dx * g / r;
  *fy = dy * g / r;
}

/* Integrate particle motion using Verlet integration. */
void step(Particle *p1, const Particle *p2, double dt) {
  double fx, fy;

  /* Compute gravitational forces. */
  grav_force(p1, p2, &fx, &fy);

  /* Update particle velocities. */
  p1->vx += fx * dt;
  p1->vy += fy * dt;

  /* Update particle positions. */
  p1->x += p1->vx * dt;
  p1->y += p1->vy * dt;
}

/* Initialize particles. */
Particle particles[MAX_PARTICLES];

int main(void) {
  int i, j;
  double dt = 0.01; /* Time step. */
  double G = 6.6743e-11; /* Gravitational constant. */

  /* Initialize particles. */
  for (i = 0; i < MAX_PARTICLES; i++) {
    double x = (i + 0.5) * 1.0;
    double y = (i + 0.5) * 1.0;
    double m = 1.0;

    init_particle(&particles[i], x, y, m);
  }

  /* Main simulation loop. */
  for (;;) {
    for (i = 0; i < MAX_PARTICLES; i++) {
      for (j = i + 1; j < MAX_PARTICLES; j++) {
        double fx, fy;

        /* Compute gravitational forces between particles. */
        grav_force(&particles[i], &particles[j], &fx, &fy);

        /* Integrate particle motion using Verlet integration. */
        step(&particles[i], &particles[j], dt);
      }
    }

    /* Print particle positions. */
    for (i = 0; i < MAX_PARTICLES; i++) {
      printf("Particle %d: (%lf, %lf)\n", i, particles[i].x, particles[i].y);
    }

    /* Sleep for some time. */
    usleep(100000);
  }

  return 0;
}