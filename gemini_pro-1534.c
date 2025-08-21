//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>

// Declare our funky variables
int uptime_seconds = 0;
int uptime_minutes = 0;
int uptime_hours = 0;
int uptime_days = 0;

// Catch those pesky signals
void signal_handler(int signum) {
  switch (signum) {
    case SIGALRM:
      uptime_seconds++;
      if (uptime_seconds >= 60) {
        uptime_seconds = 0;
        uptime_minutes++;
        if (uptime_minutes >= 60) {
          uptime_minutes = 0;
          uptime_hours++;
          if (uptime_hours >= 24) {
            uptime_hours = 0;
            uptime_days++;
          }
        }
      }
      alarm(1);
      break;
    default:
      break;
  }
}

// Kick off the uptime monitoring party
int main(void) {
  // Set up the signal handler
  signal(SIGALRM, signal_handler);

  // Start the alarm clock
  alarm(1);

  // Loop forever, monitoring our uptime
  while (1) {
    // Print out the current uptime in a flashy style
    printf("Uptime: %d days, %d hours, %d minutes, and %d seconds\n", uptime_days, uptime_hours, uptime_minutes, uptime_seconds);
    
    // Give the CPU a break
    sleep(1);
  }

  return 0;
}