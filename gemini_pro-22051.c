//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>

// Signals
static volatile sig_atomic_t tick = 0;

// Time Travel
static volatile time_t departureTime = 0;
static volatile time_t arrivalTime = 0;

// Signal Handler
static void sigalrm_handler(int signum) {
  tick = 1;
}

// Time Travel
void timeTravel() {
  // Realize
  printf("**Preparing for Time Travel...**\n");

  // Departure
  departureTime = time(NULL);
  printf("**Departure: %s**\n", ctime(&departureTime));

  // Signal
  signal(SIGALRM, sigalrm_handler);
  alarm(5);

  // Wait for Tick
  while (!tick) { }

  // Arrival
  arrivalTime = time(NULL);
  printf("**Arrival: %s**\n", ctime(&arrivalTime));

  // Compute
  printf("**Time Traveled: %ld seconds**\n", (arrivalTime - departureTime));
}

// Main
int main() {
  // Introduce
  printf("****************************************************************\n");
  printf("**          Welcome to the C Time Travel Simulator          **\n");
  printf("****************************************************************\n\n");

  // Time Travel
  timeTravel();

  // Wrap Up
  printf("****************************************************************\n");
  printf("**                     Time Travel Complete                     **\n");
  printf("****************************************************************\n\n");

  return 0;
}