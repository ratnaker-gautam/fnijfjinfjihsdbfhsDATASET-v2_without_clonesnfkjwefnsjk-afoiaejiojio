//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state (in seconds)
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 15

// Define the number of intersections
#define NUM_INTERSECTIONS 4

// Define the current state of each intersection
int current_state[NUM_INTERSECTIONS];

// Define the next state of each intersection
int next_state[NUM_INTERSECTIONS];

// Define the time remaining in the current state (in seconds)
int time_remaining[NUM_INTERSECTIONS];

// Define the flag to indicate if the program should continue running
int running = 1;

// Define the signal handler for SIGINT
void sigint_handler(int signum)
{
  // Set the running flag to 0 to indicate that the program should stop running
  running = 0;
}

// Define the main function
int main()
{
  // Register the signal handler for SIGINT
  signal(SIGINT, sigint_handler);

  // Initialize the current state of each intersection
  for (int i = 0; i < NUM_INTERSECTIONS; i++)
  {
    current_state[i] = RED;
  }

  // Initialize the next state of each intersection
  for (int i = 0; i < NUM_INTERSECTIONS; i++)
  {
    next_state[i] = GREEN;
  }

  // Initialize the time remaining in the current state (in seconds)
  for (int i = 0; i < NUM_INTERSECTIONS; i++)
  {
    time_remaining[i] = RED_DURATION;
  }

  // Loop until the running flag is set to 0
  while (running)
  {
    // Decrement the time remaining in the current state (in seconds)
    for (int i = 0; i < NUM_INTERSECTIONS; i++)
    {
      time_remaining[i]--;
    }

    // Check if the time remaining in the current state is 0
    for (int i = 0; i < NUM_INTERSECTIONS; i++)
    {
      if (time_remaining[i] == 0)
      {
        // Switch to the next state
        current_state[i] = next_state[i];

        // Update the time remaining in the current state (in seconds)
        switch (current_state[i])
        {
        case RED:
          time_remaining[i] = RED_DURATION;
          break;
        case YELLOW:
          time_remaining[i] = YELLOW_DURATION;
          break;
        case GREEN:
          time_remaining[i] = GREEN_DURATION;
          break;
        }

        // Update the next state
        switch (current_state[i])
        {
        case RED:
          next_state[i] = GREEN;
          break;
        case YELLOW:
          next_state[i] = RED;
          break;
        case GREEN:
          next_state[i] = YELLOW;
          break;
        }
      }
    }

    // Print the current state of each intersection
    for (int i = 0; i < NUM_INTERSECTIONS; i++)
    {
      switch (current_state[i])
      {
      case RED:
        printf("Intersection %d: RED\n", i);
        break;
      case YELLOW:
        printf("Intersection %d: YELLOW\n", i);
        break;
      case GREEN:
        printf("Intersection %d: GREEN\n", i);
        break;
      }
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}