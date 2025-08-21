//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <signal.h>

// Define the interval at which to check CPU usage
#define CHECK_INTERVAL 1

// Declare the function to get CPU usage
int get_cpu_usage();

// Declare the function to handle the signal
void handle_signal(int sig);

// Declare the main function
int main() {
  // Register the signal handler
  signal(SIGALRM, handle_signal);

  // Set the timer to check CPU usage every CHECK_INTERVAL seconds
  struct itimerval timer;
  timer.it_interval.tv_sec = CHECK_INTERVAL;
  timer.it_interval.tv_usec = 0;
  timer.it_value.tv_sec = CHECK_INTERVAL;
  timer.it_value.tv_usec = 0;
  setitimer(ITIMER_REAL, &timer, NULL);

  // Loop forever
  while (1) {
    // Sleep until the next timer interrupt
    pause();
  }

  return 0;
}

// Define the function to get CPU usage
int get_cpu_usage() {
  // Open the file /proc/stat
  FILE *fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    perror("Error opening /proc/stat");
    return -1;
  }

  // Read the first line of the file
  char line[1024];
  if (fgets(line, sizeof(line), fp) == NULL) {
    perror("Error reading /proc/stat");
    fclose(fp);
    return -1;
  }

  // Close the file
  fclose(fp);

  // Parse the first line of the file to get the CPU usage
  int user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
  if (sscanf(line, "cpu  %d %d %d %d %d %d %d %d %d %d", &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal, &guest, &guest_nice) != 10) {
    fprintf(stderr, "Error parsing /proc/stat\n");
    return -1;
  }

  // Calculate the CPU usage
  int total = user + nice + system + idle + iowait + irq + softirq + steal + guest + guest_nice;
  int idle_total = idle + iowait;
  int usage = (total - idle_total) * 100 / total;

  // Return the CPU usage
  return usage;
}

// Define the function to handle the signal
void handle_signal(int sig) {
  // Get the CPU usage
  int usage = get_cpu_usage();
  if (usage == -1) {
    fprintf(stderr, "Error getting CPU usage\n");
    exit(1);
  }

  // Print the CPU usage
  printf("CPU usage: %d%%\n", usage);
}