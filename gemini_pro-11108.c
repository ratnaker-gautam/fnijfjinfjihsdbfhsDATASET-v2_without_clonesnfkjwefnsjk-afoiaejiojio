//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <math.h>

// Our super-fast function to be benchmarked
double fast_function(double x) {
  return sin(x) * cos(x) * tan(x);
}

int main() {
  // Let's get pumped up for some benchmarking!

  // Grab the current time to use as a starting point
  struct timeval start, end;
  gettimeofday(&start, NULL);

  // Prepare our trusty array to store the results
  double results[10000];

  // Get ready to unleash the fury of our benchmarking loop!
  for (int i = 0; i < 10000; i++) {
    // Feel the speed as we invoke our lightning-fast function
    results[i] = fast_function(i);
  }

  // Time to wrap things up and see how we fared
  gettimeofday(&end, NULL);

  // Calculate the elapsed time and prepare to announce our triumph
  double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;

  // Behold, the triumphant results!
  printf("Benchmarking complete! Buckle up for the electrifying stats:\n");
  printf("Elapsed Time: %.6f seconds\n", elapsed);

  // Show off the average performance, a testament to our function's consistency
  double avg = 0;
  for (int i = 0; i < 10000; i++) avg += results[i];
  avg /= 10000;
  printf("Average Execution Time: %.6f seconds\n", avg);

  // Let's bask in the glory of the minimum execution time, a testament to our function's lightning speed
  double min = results[0];
  for (int i = 1; i < 10000; i++) if (results[i] < min) min = results[i];
  printf("Minimum Execution Time: %.6f seconds\n", min);

  // And finally, let's marvel at the maximum execution time, a nod to the function's ability to handle even the most demanding inputs
  double max = results[0];
  for (int i = 1; i < 10000; i++) if (results[i] > max) max = results[i];
  printf("Maximum Execution Time: %.6f seconds\n", max);

  // As we conclude, let's raise a glass to the exceptional performance we've witnessed today. Cheers to the power of benchmarking!
  return 0;
}