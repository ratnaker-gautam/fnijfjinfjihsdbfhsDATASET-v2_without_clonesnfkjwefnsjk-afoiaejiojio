//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Our wacky physics simulation!
int main(void) {
  // Create a bunch of silly objects.
  struct object {
    double mass;
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
  };

  struct object ball = {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -9.81};
  struct object box = {10.0, 1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0};

  // Set up our simulation parameters.
  double dt = 0.01;
  double t = 0.0;

  // Run the simulation for a while.
  while (t < 10.0) {
    // Calculate the forces on each object.
    double Fx_ball = -ball.mass * ball.ax;
    double Fy_ball = -ball.mass * ball.ay - ball.mass * 9.81;
    double Fz_ball = -ball.mass * ball.az;

    double Fx_box = -box.mass * box.ax;
    double Fy_box = -box.mass * box.ay - box.mass * 9.81;
    double Fz_box = -box.mass * box.az;

    // Update the accelerations of each object.
    ball.ax = Fx_ball / ball.mass;
    ball.ay = Fy_ball / ball.mass;
    ball.az = Fz_ball / ball.mass;

    box.ax = Fx_box / box.mass;
    box.ay = Fy_box / box.mass;
    box.az = Fz_box / box.mass;

    // Update the velocities of each object.
    ball.vx += ball.ax * dt;
    ball.vy += ball.ay * dt;
    ball.vz += ball.az * dt;

    box.vx += box.ax * dt;
    box.vy += box.ay * dt;
    box.vz += box.az * dt;

    // Update the positions of each object.
    ball.x += ball.vx * dt;
    ball.y += ball.vy * dt;
    ball.z += ball.vz * dt;

    box.x += box.vx * dt;
    box.y += box.vy * dt;
    box.z += box.vz * dt;

    // Print out the positions of each object.
    printf("Time: %f\n", t);
    printf("Ball: (%f, %f, %f)\n", ball.x, ball.y, ball.z);
    printf("Box: (%f, %f, %f)\n", box.x, box.y, box.z);

    // Update the time.
    t += dt;
  }

  return 0;
}