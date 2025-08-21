//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the nucleotide bases
#define A 'A'
#define C 'C'
#define G 'G'
#define T 'T'

// Define the maximum length of a read
#define MAX_READ_LENGTH 100

// Define the number of reads to generate
#define NUM_READS 1000

// Define the probability of an error in a read
#define ERROR_PROBABILITY 0.01

// Function to generate a random nucleotide base
char generate_base() {
  int r = rand() % 4;
  switch (r) {
    case 0:
      return A;
    case 1:
      return C;
    case 2:
      return G;
    case 3:
      return T;
    default:
      return A;
  }
}

// Function to generate a random read
char *generate_read() {
  // Allocate memory for the read
  char *read = malloc(MAX_READ_LENGTH + 1);
  if (read == NULL) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  // Generate the read
  for (int i = 0; i < MAX_READ_LENGTH; i++) {
    read[i] = generate_base();
  }
  read[MAX_READ_LENGTH] = '\0';

  // Introduce errors into the read
  for (int i = 0; i < MAX_READ_LENGTH; i++) {
    if ((double)rand() / RAND_MAX < ERROR_PROBABILITY) {
      read[i] = generate_base();
    }
  }

  // Return the read
  return read;
}

// Function to write the reads to a file
void write_reads_to_file(char *filename) {
  // Open the file
  FILE *fp = fopen(filename, "w");
  if (fp == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  // Write the reads to the file
  for (int i = 0; i < NUM_READS; i++) {
    char *read = generate_read();
    fprintf(fp, "%s\n", read);
    free(read);
  }

  // Close the file
  fclose(fp);
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Generate the reads
  char *reads[NUM_READS];
  for (int i = 0; i < NUM_READS; i++) {
    reads[i] = generate_read();
  }

  // Write the reads to a file
  write_reads_to_file("reads.txt");

  // Free the memory allocated for the reads
  for (int i = 0; i < NUM_READS; i++) {
    free(reads[i]);
  }

  return 0;
}