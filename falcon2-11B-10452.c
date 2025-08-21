//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// define the robot's current position
int x = 0;
int y = 0;

// define the robot's movement speed
int speed = 1;

// define the robot's maximum movement distance
int maxDistance = 10;

// define the robot's current direction
int direction = 0;

// define the robot's maximum speed
int maxSpeed = 5;

int main() {
  // loop infinitely to allow continuous movement
  while (1) {
    // get the current position of the robot
    getchar();
    // check if the robot has reached the end of its movement distance
    if (x >= maxDistance || y >= maxDistance) {
      // if the robot has reached the end of its movement distance,
      // move it back to the starting position
      x = 0;
      y = 0;
      // check if the robot has reached the maximum speed
      if (speed >= maxSpeed) {
        // if the robot has reached the maximum speed,
        // stop it and change its direction
        speed = 0;
        direction = (direction + 1) % 4;
      }
      // otherwise, increase the robot's speed
      else {
        speed++;
      }
      // check if the robot has reached the maximum speed again
      if (speed >= maxSpeed) {
        // if the robot has reached the maximum speed again,
        // stop it and change its direction
        speed = 0;
        direction = (direction + 1) % 4;
      }
    }
    // move the robot in the current direction
    switch (direction) {
      case 0: // move forward
        if (x + speed >= maxDistance) {
          x = maxDistance - speed;
        }
        else {
          x += speed;
        }
        break;
      case 1: // move left
        if (y + speed >= maxDistance) {
          y = maxDistance - speed;
        }
        else {
          y += speed;
        }
        break;
      case 2: // move right
        if (x - speed <= -maxDistance) {
          x = -maxDistance + speed;
        }
        else {
          x -= speed;
        }
        break;
      case 3: // move backward
        if (y - speed <= -maxDistance) {
          y = -maxDistance + speed;
        }
        else {
          y -= speed;
        }
        break;
    }
    // print the current position of the robot
    printf("Robot position: (%d, %d)\n", x, y);
  }
  return 0;
}