//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * This program reads a log file and prints out the number of times
 * each unique IP address appears in the log file.
 */

int main(int argc, char *argv[]) {
  // Check if the user provided a log file name.
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <log file>\n", argv[0]);
    return 1;
  }

  // Open the log file.
  FILE *log_file = fopen(argv[1], "r");
  if (log_file == NULL) {
    perror("fopen");
    return 1;
  }

  // Create a hash table to store the unique IP addresses.
  #define NUM_BUCKETS 10000
  int *ip_counts[NUM_BUCKETS];
  for (int i = 0; i < NUM_BUCKETS; i++) {
    ip_counts[i] = 0;
  }

  // Read each line of the log file.
  char line[1024];
  while (fgets(line, sizeof(line), log_file) != NULL) {
    // Get the IP address from the line.
    char *ip_address = strtok(line, " ");

    // Hash the IP address into a bucket.
    unsigned int hash_value = 0;
    for (int i = 0; i < strlen(ip_address); i++) {
      hash_value += ip_address[i];
    }
    int bucket = hash_value % NUM_BUCKETS;

    // Increment the count for the IP address in the bucket.
    ip_counts[bucket]++;
  }

  // Close the log file.
  fclose(log_file);

  // Print out the number of times each unique IP address appears in the log file.
  for (int i = 0; i < NUM_BUCKETS; i++) {
    if (ip_counts[i] > 0) {
      printf("%d %d\n", i, ip_counts[i]);
    }
  }

  return 0;
}