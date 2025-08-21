//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the possible nucleotides
#define A 'A'
#define C 'C'
#define G 'G'
#define T 'T'

// Define the length of the genome
#define GENOME_LENGTH 100

// Define the number of reads
#define NUM_READS 100

// Define the maximum read length
#define MAX_READ_LENGTH 20

// Define the probability of an error in a read
#define ERROR_PROBABILITY 0.01

// Generate a random nucleotide
char generate_nucleotide() {
  // Generate a random number between 0 and 3
  int random_number = rand() % 4;

  // Return the corresponding nucleotide
  switch (random_number) {
    case 0:
      return A;
    case 1:
      return C;
    case 2:
      return G;
    case 3:
      return T;
    default:
      return '\0';
  }
}

// Generate a random read
char *generate_read() {
  // Allocate memory for the read
  char *read = malloc(MAX_READ_LENGTH + 1);

  // Generate a random read length
  int read_length = rand() % MAX_READ_LENGTH + 1;

  // Generate the read
  for (int i = 0; i < read_length; i++) {
    read[i] = generate_nucleotide();
  }

  // Terminate the read with a null character
  read[read_length] = '\0';

  // Return the read
  return read;
}

// Introduce errors into a read
void introduce_errors(char *read) {
  // Generate a random number between 0 and the length of the read
  int random_number = rand() % strlen(read);

  // Introduce an error at the random position
  if ((double)rand() / RAND_MAX < ERROR_PROBABILITY) {
    read[random_number] = generate_nucleotide();
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the genome
  char genome[GENOME_LENGTH + 1];
  for (int i = 0; i < GENOME_LENGTH; i++) {
    genome[i] = generate_nucleotide();
  }

  // Terminate the genome with a null character
  genome[GENOME_LENGTH] = '\0';

  // Generate the reads
  char reads[NUM_READS][MAX_READ_LENGTH + 1];
  for (int i = 0; i < NUM_READS; i++) {
    strcpy(reads[i], generate_read());

    // Introduce errors into the read
    introduce_errors(reads[i]);
  }

  // Print the genome
  printf("Genome: %s\n", genome);

  // Print the reads
  printf("Reads:\n");
  for (int i = 0; i < NUM_READS; i++) {
    printf("%s\n", reads[i]);
  }

  return 0;
}