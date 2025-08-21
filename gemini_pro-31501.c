//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define N 100  // Lattice size
#define P 0.5  // Probability of site occupation

// Lattice of sites
int lattice[N][N];

// Function to generate a random lattice
void generate_lattice() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      lattice[i][j] = (rand() < P * RAND_MAX) ? 1 : 0;
    }
  }
}

// Function to display the lattice
void display_lattice() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", lattice[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a site is occupied
int is_occupied(int i, int j) {
  return lattice[i][j] == 1;
}

// Function to check if a site is percolating
int is_percolating(int i, int j) {
  // Check if the site is occupied
  if (!is_occupied(i, j)) {
    return 0;
  }

  // Check if the site is connected to the top of the lattice
  if (i == 0) {
    return 1;
  }

  // Check if the site is connected to any of the neighboring sites
  if (is_percolating(i - 1, j) || is_percolating(i, j - 1) || is_percolating(i, j + 1)) {
    return 1;
  }

  // Otherwise, the site is not percolating
  return 0;
}

// Function to compute the fraction of percolating sites
double compute_percolation_fraction() {
  int num_percolating = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (is_percolating(i, j)) {
        num_percolating++;
      }
    }
  }
  return (double)num_percolating / (N * N);
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Generate a random lattice
  generate_lattice();

  // Display the lattice
  display_lattice();

  // Compute the fraction of percolating sites
  double percolation_fraction = compute_percolation_fraction();

  // Print the percolation fraction
  printf("Percolation fraction: %f\n", percolation_fraction);

  return 0;
}