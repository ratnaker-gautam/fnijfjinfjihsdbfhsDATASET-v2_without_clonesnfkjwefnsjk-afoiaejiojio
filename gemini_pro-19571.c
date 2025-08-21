//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Nucleotide types
#define A 0
#define C 1
#define G 2
#define T 3

// Recursively generate a random DNA sequence
char *generate_sequence(int length) {
  if (length <= 0) {
    return "";
  }

  // Choose a random nucleotide
  int nucleotide = rand() % 4;

  // Recursively generate the rest of the sequence
  char *rest_of_sequence = generate_sequence(length - 1);

  // Allocate memory for the complete sequence
  char *sequence = malloc(strlen(rest_of_sequence) + 2);

  // Copy the rest of the sequence into the complete sequence
  strcpy(sequence, rest_of_sequence);

  // Append the randomly chosen nucleotide to the complete sequence
  sequence[strlen(sequence)] = nucleotide;

  // Terminate the sequence with a null character
  sequence[strlen(sequence) + 1] = '\0';

  // Free the memory allocated for the rest of the sequence
  free(rest_of_sequence);

  // Return the complete sequence
  return sequence;
}

// Print a DNA sequence
void print_sequence(char *sequence) {
  printf("%s\n", sequence);
}

// Free the memory allocated for a DNA sequence
void free_sequence(char *sequence) {
  free(sequence);
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Generate a random DNA sequence
  char *sequence = generate_sequence(100);

  // Print the DNA sequence
  print_sequence(sequence);

  // Free the memory allocated for the DNA sequence
  free_sequence(sequence);

  return 0;
}