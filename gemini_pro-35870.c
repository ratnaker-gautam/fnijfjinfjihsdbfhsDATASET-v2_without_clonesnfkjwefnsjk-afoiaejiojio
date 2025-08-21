//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
// Gravitational Constant
#define G 6.674e-11

// Time Step
#define DT 3600.0 // 1 hour

// Masses of Celestial Bodies (kg)
#define M_SUN 1.989e30
#define M_MERCURY 3.302e23
#define M_VENUS 4.867e24
#define M_EARTH 5.972e24
#define M_MARS 6.417e23
#define M_JUPITER 1.899e27
#define M_SATURN 5.685e26
#define M_URANUS 8.683e25
#define M_NEPTUNE 1.024e26

// Number of Celestial Bodies
#define NUM_BODIES 9

// Celestial Body Structure
typedef struct body {
  double mass; // (kg)
  double pos[3]; // (m)
  double vel[3]; // (m/s)
} body;

// Initializes the Solar System
void init_system(body bodies[]) {
  // Sun
  bodies[0].mass = M_SUN;
  bodies[0].pos[0] = 0.0;
  bodies[0].pos[1] = 0.0;
  bodies[0].pos[2] = 0.0;
  bodies[0].vel[0] = 0.0;
  bodies[0].vel[1] = 0.0;
  bodies[0].vel[2] = 0.0;

  // Mercury
  bodies[1].mass = M_MERCURY;
  bodies[1].pos[0] = 5.79e10;
  bodies[1].pos[1] = 0.0;
  bodies[1].pos[2] = 0.0;
  bodies[1].vel[0] = 0.0;
  bodies[1].vel[1] = 47.4e3;
  bodies[1].vel[2] = 0.0;

  // Venus
  bodies[2].mass = M_VENUS;
  bodies[2].pos[0] = 1.082e11;
  bodies[2].pos[1] = 0.0;
  bodies[2].pos[2] = 0.0;
  bodies[2].vel[0] = 0.0;
  bodies[2].vel[1] = 35.0e3;
  bodies[2].vel[2] = 0.0;

  // Earth
  bodies[3].mass = M_EARTH;
  bodies[3].pos[0] = 1.496e11;
  bodies[3].pos[1] = 0.0;
  bodies[3].pos[2] = 0.0;
  bodies[3].vel[0] = 0.0;
  bodies[3].vel[1] = 30.0e3;
  bodies[3].vel[2] = 0.0;

  // Mars
  bodies[4].mass = M_MARS;
  bodies[4].pos[0] = 2.279e11;
  bodies[4].pos[1] = 0.0;
  bodies[4].pos[2] = 0.0;
  bodies[4].vel[0] = 0.0;
  bodies[4].vel[1] = 24.1e3;
  bodies[4].vel[2] = 0.0;

  // Jupiter
  bodies[5].mass = M_JUPITER;
  bodies[5].pos[0] = 7.785e11;
  bodies[5].pos[1] = 0.0;
  bodies[5].pos[2] = 0.0;
  bodies[5].vel[0] = 0.0;
  bodies[5].vel[1] = 13.1e3;
  bodies[5].vel[2] = 0.0;

  // Saturn
  bodies[6].mass = M_SATURN;
  bodies[6].pos[0] = 1.433e12;
  bodies[6].pos[1] = 0.0;
  bodies[6].pos[2] = 0.0;
  bodies[6].vel[0] = 0.0;
  bodies[6].vel[1] = 9.7e3;
  bodies[6].vel[2] = 0.0;

  // Uranus
  bodies[7].mass = M_URANUS;
  bodies[7].pos[0] = 2.872e12;
  bodies[7].pos[1] = 0.0;
  bodies[7].pos[2] = 0.0;
  bodies[7].vel[0] = 0.0;
  bodies[7].vel[1] = 6.8e3;
  bodies[7].vel[2] = 0.0;

  // Neptune
  bodies[8].mass = M_NEPTUNE;
  bodies[8].pos[0] = 4.504e12;
  bodies[8].pos[1] = 0.0;
  bodies[8].pos[2] = 0.0;
  bodies[8].vel[0] = 0.0;
  bodies[8].vel[1] = 5.4e3;
  bodies[8].vel[2] = 0.0;
}

// Calculates the gravitational force between two bodies
void calc_grav_force(body *body1, body *body2, double *force) {
  double dx = body2->pos[0] - body1->pos[0];
  double dy = body2->pos[1] - body1->pos[1];
  double dz = body2->pos[2] - body1->pos[2];

  double r2 = dx * dx + dy * dy + dz * dz;
  double r = sqrt(r2);

  double f = G * body1->mass * body2->mass / r2;

  force[0] = f * dx / r;
  force[1] = f * dy / r;
  force[2] = f * dz / r;
}

// Updates the positions and velocities of the bodies
void update_system(body bodies[], int num_bodies) {
  // Calculate gravitational forces
  double forces[num_bodies][3];
  for (int i = 0; i < num_bodies; i++) {
    for (int j = i + 1; j < num_bodies; j++) {
      calc_grav_force(&bodies[i], &bodies[j], forces[i]);
      calc_grav_force(&bodies[j], &bodies[i], forces[j]);
    }
  }

  // Update positions and velocities
  for (int i = 0; i < num_bodies; i++) {
    bodies[i].pos[0] += bodies[i].vel[0] * DT + 0.5 * forces[i][0] * DT * DT;
    bodies[i].pos[1] += bodies[i].vel[1] * DT + 0.5 * forces[i][1] * DT * DT;
    bodies[i].pos[2] += bodies[i].vel[2] * DT + 0.5 * forces[i][2] * DT * DT;
    bodies[i].vel[0] += 0.5 * (forces[i][0] + forces[i][0]) * DT;
    bodies[i].vel[1] += 0.5 * (forces[i][1] + forces[i][1]) * DT;
    bodies[i].vel[2] += 0.5 * (forces[i][2] + forces[i][2]) * DT;
  }
}

// Main function
int main() {
  // Initialize the Solar System
  body bodies[NUM_BODIES];
  init_system(bodies);

  // Simulate the Solar System
  for (int i = 0; i < 1000000; i++) {
    update_system(bodies, NUM_BODIES);
  }

  return 0;
}