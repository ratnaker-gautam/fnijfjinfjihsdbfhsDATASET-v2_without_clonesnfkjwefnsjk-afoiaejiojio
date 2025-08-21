//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: retro
#include <stdio.h>
#include <time.h>

int main() {
   char direction = 'U';
   int altitude = 0;
   int velocity = 100;
   int counter = 0;
   int moveTime = 1000;
   int moveTimeLeft = moveTime;
   int moveDirection = 0;
   int maxAltitude = 1000;

   while(1) {
      // Set the direction of movement
      if(direction == 'U') {
         moveDirection = 1;
      } else if(direction == 'D') {
         moveDirection = -1;
      } else if(direction == 'L') {
         moveDirection = -1;
      } else if(direction == 'R') {
         moveDirection = 1;
      }

      // Increase or decrease altitude
      if(altitude >= maxAltitude) {
         altitude = maxAltitude;
      } else if(altitude <= 0) {
         altitude = 0;
      } else {
         altitude += moveDirection * velocity;
      }

      // Check if the drone has moved for a certain amount of time
      moveTimeLeft -= 1;
      if(moveTimeLeft <= 0) {
         moveTimeLeft = moveTime;
         direction = 'N';
      }

      // Print the current altitude
      printf("Altitude: %d\n", altitude);

      // Print the direction of movement
      printf("Direction: %c\n", direction);

      // Print the remaining time
      printf("Time left: %d\n", moveTimeLeft);

      // Update the time counter
      counter++;
   }

   return 0;
}