//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the states of the traffic light
#define STATE_RED    0
#define STATE_YELLOW 1
#define STATE_GREEN  2

// Define the duration of each state (in seconds)
#define DURATION_RED    5
#define DURATION_YELLOW 2
#define DURATION_GREEN  8

// Define the chance of a car arriving at each intersection (0-100)
#define CHANCE_ARRIVAL_NORTH  20
#define CHANCE_ARRIVAL_EAST   30
#define CHANCE_ARRIVAL_SOUTH  25
#define CHANCE_ARRIVAL_WEST   25

// Function to generate a random number between 0 and 100
int rand_int(int max) {
  return rand() % (max + 1);
}

// Function to simulate the arrival of a car at an intersection
int arrive_car(int chance) {
  return rand_int(100) < chance;
}

// Function to simulate the traffic light controller
void traffic_light_controller() {

   // Initialize the state of the traffic light to red.
   int state = STATE_RED;
   while(1) {

     // Print the current state of the traffic light
     printf("Traffic Light State: ");
     switch (state) {
       case STATE_RED:
         printf("RED\n");
         break;
       case STATE_YELLOW:
         printf("YELLOW\n");
         break;
       case STATE_GREEN:
         printf("GREEN\n");
         break;
     }

     // Check if a car has arrived at any of the intersections.
     int car_north = arrive_car(CHANCE_ARRIVAL_NORTH);
     int car_east = arrive_car(CHANCE_ARRIVAL_EAST);
     int car_south = arrive_car(CHANCE_ARRIVAL_SOUTH);
     int car_west = arrive_car(CHANCE_ARRIVAL_WEST);

     // Update the state of the traffic light based on the cars that have arrived.
     switch (state) {
       case STATE_RED:
         if (car_north || car_east || car_south || car_west) {
           state = STATE_YELLOW;
         }
         break;
       case STATE_YELLOW:
         state = STATE_GREEN;
         break;
       case STATE_GREEN:
         if (!car_north && !car_east && !car_south && !car_west) {
           state = STATE_RED;
         }
         break;
     }

     // Sleep for the duration of the current state.
     sleep(DURATION_RED);
   }
}

int main() {

   // Seed the random number generator.
   srand(time(NULL));

   // Run the traffic light controller.
   traffic_light_controller();

   return 0;
}