//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <signal.h>
#include <time.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/wait.h>

// Unveiling the secrets of the temperature realm...

// Keep calm and measure on...
float measure_temp() {
  // A touch of randomness to spice things up...
  srand(time(NULL));
  return ((float)rand()) / RAND_MAX * 100;
}

// Let's make some noise when it gets too hot!
void alarm_handler(int signum) {
  printf("\a");
  fflush(stdout);
}

// Time to hit the hay for a bit...
void wait_a_while(int secs) {
  sleep(secs);
}

// The mind-bending magic begins here!
int main() {
  // Set the alarm to 30 degrees, the point of no return...
  float alarm_temp = 30.0;

  // Prepare for the unexpected...
  struct sigaction sa;
  sa.sa_handler = &alarm_handler;
  sigaction(SIGALRM, &sa, NULL);

  // Let's loop forever, chasing the elusive perfect temperature...
  while (true) {
    // Measure the temperature, unveiling the secrets of the moment...
    float current_temp = measure_temp();
    printf("Current temperature: %.2f\n", current_temp);

    // Is it time to ring the alarm? The suspense builds...
    if (current_temp >= alarm_temp) {
      // A symphony of beeps, a warning from the abyss...
      kill(getpid(), SIGALRM);
    }

    // Take a moment to reflect, to ponder the meaning of it all...
    wait_a_while(1);
  }

  return 0;
}