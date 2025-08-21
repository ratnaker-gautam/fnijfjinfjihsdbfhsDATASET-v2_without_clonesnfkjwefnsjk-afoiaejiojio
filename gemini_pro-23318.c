//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define BUF_SIZE 1024
#define URL "http://speedtest.net/speedtest-config.php"

int main() {
  // Initialize variables
  FILE *fp;
  struct timeval tv1, tv2;
  double elapsed;
  char buf[BUF_SIZE];
  int bytes_received = 0;
  int total_bytes = 0;

  // Open connection to server
  fp = fopen(URL, "r");
  if (fp == NULL) {
    perror("Error opening connection to server");
    exit(1);
  }

  // Start timer
  gettimeofday(&tv1, NULL);

  // Read data from server
  while (fgets(buf, BUF_SIZE, fp) != NULL) {
    bytes_received += strlen(buf);
    total_bytes += strlen(buf);
  }

  // Stop timer
  gettimeofday(&tv2, NULL);

  // Calculate elapsed time
  elapsed = (tv2.tv_sec - tv1.tv_sec) + (tv2.tv_usec - tv1.tv_usec) / 1000000.0;

  // Calculate download speed
  double speed = (double)total_bytes / elapsed;

  // Convert to Mbps
  speed /= 1024.0 * 1024.0;

  // Print results
  printf("Download speed: %.2f Mbps\n", speed);

  // Close connection to server
  fclose(fp);

  return 0;
}