//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BASE_PAIR_LENGTH 1000000
#define NUM_READS 1000
#define READ_LENGTH 100

// Declare the DNA sequence
char dna[BASE_PAIR_LENGTH];

// Declare the read sequences
char reads[NUM_READS][READ_LENGTH];

// Function to generate a random DNA sequence
void generate_dna(void) {
  srand(time(NULL));

  for (int i = 0; i < BASE_PAIR_LENGTH; i++) {
    int base_pair = rand() % 4;

    switch (base_pair) {
      case 0:
        dna[i] = 'A';
        break;
      case 1:
        dna[i] = 'C';
        break;
      case 2:
        dna[i] = 'G';
        break;
      case 3:
        dna[i] = 'T';
        break;
    }
  }
}

// Function to generate random reads from the DNA sequence
void generate_reads(void) {
  srand(time(NULL));

  for (int i = 0; i < NUM_READS; i++) {
    int start_position = rand() % (BASE_PAIR_LENGTH - READ_LENGTH);

    for (int j = 0; j < READ_LENGTH; j++) {
      reads[i][j] = dna[start_position + j];
    }
  }
}

// Function to print the DNA sequence
void print_dna(void) {
  for (int i = 0; i < BASE_PAIR_LENGTH; i++) {
    printf("%c", dna[i]);
  }

  printf("\n");
}

// Function to print the read sequences
void print_reads(void) {
  for (int i = 0; i < NUM_READS; i++) {
    for (int j = 0; j < READ_LENGTH; j++) {
      printf("%c", reads[i][j]);
    }

    printf("\n");
  }
}

// Main function
int main(void) {
  // Generate the DNA sequence
  generate_dna();

  // Generate the read sequences
  generate_reads();

  // Print the DNA sequence
  printf("DNA Sequence:\n");
  print_dna();

  // Print the read sequences
  printf("\nRead Sequences:\n");
  print_reads();

  return 0;
}