//Code Llama-13B DATASET v1.0 Category: Physics simulation ; Style: inquisitive
/*
 * Physics Simulation Example Program
 *
 * In this program, we simulate the motion of a ball that is thrown vertically upwards.
 * We use the equations of motion to calculate the ball's position and velocity at each
 * time step, and then use these values to plot the ball's trajectory.
 */

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the constants
#define G 9.8 // acceleration due to gravity (m/s^2)
#define THETA 45.0 // angle of launch (degrees)
#define V0 10.0 // initial velocity (m/s)
#define T 5.0 // time (s)

// Define the struct for storing the ball's position and velocity
struct ball {
  double x; // x position (m)
  double y; // y position (m)
  double vx; // x velocity (m/s)
  double vy; // y velocity (m/s)
};

// Function to calculate the ball's position and velocity at each time step
void calculate_ball_position(struct ball *ball, double t) {
  ball->x = ball->vx * t; // calculate the x position
  ball->y = ball->vy * t - 0.5 * G * t * t; // calculate the y position
  ball->vx = V0 * cos(THETA * M_PI / 180.0); // calculate the x velocity
  ball->vy = V0 * sin(THETA * M_PI / 180.0) - G * t; // calculate the y velocity
}

// Function to plot the ball's trajectory
void plot_ball_trajectory(struct ball *ball) {
  double t = 0.0;
  while (t <= T) {
    calculate_ball_position(ball, t);
    printf("Time: %f, X Position: %f, Y Position: %f\n", t, ball->x, ball->y);
    t += 0.1;
  }
}

int main() {
  struct ball ball;
  ball.x = 0.0;
  ball.y = 0.0;
  ball.vx = V0 * cos(THETA * M_PI / 180.0);
  ball.vy = V0 * sin(THETA * M_PI / 180.0);

  plot_ball_trajectory(&ball);

  return 0;
}