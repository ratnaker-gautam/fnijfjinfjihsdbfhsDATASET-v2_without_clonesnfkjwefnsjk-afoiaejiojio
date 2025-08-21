//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define DT 0.01  // Time step (seconds)
#define G 6.67e-11  // Gravitational constant (N m^2 kg^-2)
#define NUM_BODIES 100

typedef struct{
  double m;  // Mass (kg)
  double r[3];  // Position (m)
  double v[3];  // Velocity (m/s)
} Body;

Body bodies[NUM_BODIES];

void calculateForces(){
  for(int i = 0; i < NUM_BODIES; i++){
    for(int j = i + 1; j < NUM_BODIES; j++){
      double dx = bodies[j].r[0] - bodies[i].r[0];
      double dy = bodies[j].r[1] - bodies[i].r[1];
      double dz = bodies[j].r[2] - bodies[i].r[2];
      
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * bodies[i].m * bodies[j].m / (r * r);
      
      bodies[i].v[0] += DT * f * dx / r;
      bodies[i].v[1] += DT * f * dy / r;
      bodies[i].v[2] += DT * f * dz / r;
      
      bodies[j].v[0] -= DT * f * dx / r;
      bodies[j].v[1] -= DT * f * dy / r;
      bodies[j].v[2] -= DT * f * dz / r;
    }
  }
}

void updatePositions(){
  for(int i = 0; i < NUM_BODIES; i++){
    bodies[i].r[0] += DT * bodies[i].v[0];
    bodies[i].r[1] += DT * bodies[i].v[1];
    bodies[i].r[2] += DT * bodies[i].v[2];
  }
}

void visualize(){
  // Your own code here to visualize the bodies.
}

int main(){
  // Initialize the bodies.
  for(int i = 0; i < NUM_BODIES; i++){
    bodies[i].m = 1.0;
    bodies[i].r[0] = i * 10.0;
    bodies[i].r[1] = 0.0;
    bodies[i].r[2] = 0.0;
    
    bodies[i].v[0] = 0.0;
    bodies[i].v[1] = 0.0;
    bodies[i].v[2] = 0.0;
  }
  
  // Run the simulation.
  for(int t = 0; t < 10000; t++){
    calculateForces();
    updatePositions();
    visualize();
  }
  
  return 0;
}