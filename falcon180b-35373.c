//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DNA_SEQUENCE_LENGTH 1000000
#define MAX_DNA_BASES 4

// DNA bases
#define A 0
#define C 1
#define G 2
#define T 3

int main() {
  char dna_sequence[MAX_DNA_SEQUENCE_LENGTH];
  int sequence_length;

  // Get DNA sequence from user
  printf("Enter DNA sequence: ");
  fgets(dna_sequence, MAX_DNA_SEQUENCE_LENGTH, stdin);

  // Remove newline character from end of sequence
  dna_sequence[strcspn(dna_sequence, "\n")] = '\0';

  // Get sequence length
  sequence_length = strlen(dna_sequence);

  // Check if sequence is valid (contains only A, C, G, T)
  for (int i = 0; i < sequence_length; i++) {
    if (!isalpha(dna_sequence[i])) {
      printf("Invalid DNA sequence. Please enter a sequence containing only A, C, G, and T.\n");
      return 1;
    }
  }

  // Count number of occurrences of each DNA base
  int base_counts[MAX_DNA_BASES] = {0};
  for (int i = 0; i < sequence_length; i++) {
    if (dna_sequence[i] == 'A' || dna_sequence[i] == 'a') {
      base_counts[A]++;
    } else if (dna_sequence[i] == 'C' || dna_sequence[i] == 'c') {
      base_counts[C]++;
    } else if (dna_sequence[i] == 'G' || dna_sequence[i] == 'g') {
      base_counts[G]++;
    } else if (dna_sequence[i] == 'T' || dna_sequence[i] == 't') {
      base_counts[T]++;
    } else {
      // DNA sequence contains invalid characters
      printf("Invalid DNA sequence. Please enter a sequence containing only A, C, G, and T.\n");
      return 1;
    }
  }

  // Print DNA sequence statistics
  printf("DNA sequence length: %d\n", sequence_length);
  printf("A: %d\n", base_counts[A]);
  printf("C: %d\n", base_counts[C]);
  printf("G: %d\n", base_counts[G]);
  printf("T: %d\n", base_counts[T]);

  return 0;
}