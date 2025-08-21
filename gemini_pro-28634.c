//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846

int main() {
  // Initialize the drone's position and orientation
  double x = 0.0, y = 0.0, z = 0.0;
  double yaw = 0.0, pitch = 0.0, roll = 0.0;

  // Initialize the remote control's inputs
  double throttle = 0.0, yaw_rate = 0.0, pitch_rate = 0.0, roll_rate = 0.0;

  // Main control loop
  while (1) {
    // Update the drone's position and orientation based on the remote control's inputs
    x += throttle * cos(yaw) * cos(pitch);
    y += throttle * sin(yaw) * cos(pitch);
    z += throttle * sin(pitch);
    yaw += yaw_rate;
    pitch += pitch_rate;
    roll += roll_rate;

    // Limit the drone's position and orientation to prevent it from flying out of bounds
    if (x < 0.0) {
      x = 0.0;
    } else if (x > 100.0) {
      x = 100.0;
    }
    if (y < 0.0) {
      y = 0.0;
    } else if (y > 100.0) {
      y = 100.0;
    }
    if (z < 0.0) {
      z = 0.0;
    } else if (z > 100.0) {
      z = 100.0;
    }
    if (yaw < -PI) {
      yaw += 2 * PI;
    } else if (yaw > PI) {
      yaw -= 2 * PI;
    }
    if (pitch < -PI / 2) {
      pitch = -PI / 2;
    } else if (pitch > PI / 2) {
      pitch = PI / 2;
    }
    if (roll < -PI) {
      roll += 2 * PI;
    } else if (roll > PI) {
      roll -= 2 * PI;
    }

    // Print the drone's position and orientation to the console
    printf("x: %.2f, y: %.2f, z: %.2f\n", x, y, z);
    printf("yaw: %.2f, pitch: %.2f, roll: %.2f\n", yaw, pitch, roll);

    // Sleep for 10 milliseconds before the next iteration of the loop
    usleep(10000);
  }

  return 0;
}