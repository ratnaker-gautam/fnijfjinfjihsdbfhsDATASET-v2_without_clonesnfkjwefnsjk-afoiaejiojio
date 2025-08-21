//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_SERVERS 5
#define NUM_TESTS 10
#define CHUNK_SIZE 1024

unsigned long long int get_ms_time() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (unsigned long long int)(tv.tv_sec * 1000000 + tv.tv_usec);
}

double calculate_speed(unsigned long long int elapsed_time, unsigned long long int num_bytes) {
  return ((double)num_bytes / elapsed_time) * 8.0 / 1000000.0;
}

double calculate_average_speed(double *speeds, int num_speeds) {
  double sum = 0.0;
  for (int i = 0; i < num_speeds; i++) {
    sum += speeds[i];
  }
  return sum / num_speeds;
}

int main() {
  // Initialize variables
  char *servers[NUM_SERVERS] = {"www.google.com", "www.yahoo.com", "www.amazon.com", "www.microsoft.com", "www.apple.com"};
  double speeds[NUM_SERVERS * NUM_TESTS];
  unsigned long long int elapsed_times[NUM_SERVERS * NUM_TESTS];
  double average_speeds[NUM_SERVERS];

  // Loop over servers and tests
  for (int i = 0; i < NUM_SERVERS; i++) {
    for (int j = 0; j < NUM_TESTS; j++) {
      // Calculate elapsed time and num bytes
      unsigned long long int start_time = get_ms_time();
      unsigned long long int num_bytes = 0;
      for (int k = 0; k < CHUNK_SIZE; k++) {
        num_bytes += strlen(servers[i]);
      }
      unsigned long long int end_time = get_ms_time();

      // Store speed
      elapsed_times[i * NUM_TESTS + j] = end_time - start_time;
      speeds[i * NUM_TESTS + j] = calculate_speed(elapsed_times[i * NUM_TESTS + j], num_bytes);
    }

    // Calculate average speed
    average_speeds[i] = calculate_average_speed(speeds + i * NUM_TESTS, NUM_TESTS);
  }

  // Print results
  printf("Server\t\tAverage Speed (Mbps)\n");
  for (int i = 0; i < NUM_SERVERS; i++) {
    printf("%s\t%f\n", servers[i], average_speeds[i]);
  }

  return 0;
}