//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main()
{
   int x, y, angle, speed;
   float dist, time;
   char move;

   printf("Welcome to the Robot Movement Control Program!\n");
   printf("Please enter the robot's initial position (x,y): ");
   scanf("%d %d", &x, &y);

   printf("Please enter the robot's initial angle: ");
   scanf("%d", &angle);

   printf("Please enter the robot's initial speed: ");
   scanf("%d", &speed);

   printf("Please enter the distance to move: ");
   scanf("%f", &dist);

   printf("Please enter the time to move: ");
   scanf("%f", &time);

   move = getchar();
   printf("Robot is moving...\n");

   while (move!= '\n') {
      if (move == 'w') {
         y += speed;
      } else if (move =='s') {
         y -= speed;
      } else if (move == 'a') {
         angle += speed;
      } else if (move == 'd') {
         angle -= speed;
      } else {
         printf("Invalid command. Please try again.\n");
         move = getchar();
      }

      dist = sqrt(pow(x - y, 2) + pow(angle, 2));

      if (dist >= dist) {
         break;
      }
   }

   printf("Robot has reached its destination!\n");
   printf("Robot's final position (x,y): %d %d\n", x, y);
   printf("Robot's final angle: %d\n", angle);

   return 0;
}