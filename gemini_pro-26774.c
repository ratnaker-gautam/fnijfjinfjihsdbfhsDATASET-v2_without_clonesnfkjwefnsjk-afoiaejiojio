//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
// C Percolation Simulator 2D
// Simulates percolation in a 2D lattice.

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Lattice size
#define L 100

// Probability of a site being open
#define P 0.5

// Data type for a site
typedef struct site {
  bool open;  // Is the site open?
  int  label; // Label of the cluster to which the site belongs
} site;

// Create a new lattice
site lattice[L][L];

// Initialize the lattice to be closed
void init_lattice() {
  for (int i = 0; i < L; i++) {
    for (int j = 0; j < L; j++) {
      lattice[i][j].open = false;
      lattice[i][j].label = -1;
    }
  }
}

// Open a site
void open_site(int i, int j) {
  lattice[i][j].open = true;
}

// Print the lattice
void print_lattice() {
  for (int i = 0; i < L; i++) {
    for (int j = 0; j < L; j++) {
      printf("%c", lattice[i][j].open ? 'X' : '.');
    }
    printf("\n");
  }
}

// Check if a site is open
bool is_open(int i, int j) {
  return lattice[i][j].open;
}

// Check if a site is labeled
bool is_labeled(int i, int j) {
  return lattice[i][j].label != -1;
}

// Label a site
void label_site(int i, int j, int label) {
  lattice[i][j].label = label;
}

// Get the label of a site
int get_label(int i, int j) {
  return lattice[i][j].label;
}

// Find the root of a cluster
int find_root(int label) {
  while (get_label(label / L, label % L) != label) {
    label = get_label(label / L, label % L);
  }
  return label;
}

// Union two clusters
void union_clusters(int label1, int label2) {
  int root1 = find_root(label1);
  int root2 = find_root(label2);
  if (root1 != root2) {
    if (root1 < root2) {
      label_site(root2 / L, root2 % L, root1);
    } else {
      label_site(root1 / L, root1 % L, root2);
    }
  }
}

// Check if the lattice percolates
bool percolates() {
  for (int i = 0; i < L; i++) {
    if (is_open(i, 0) && is_open(i, L - 1)) {
      return true;
    }
  }
  return false;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the lattice
  init_lattice();

  // Open sites
  for (int i = 0; i < L; i++) {
    for (int j = 0; j < L; j++) {
      if (rand() < P * RAND_MAX) {
        open_site(i, j);
      }
    }
  }

  // Label clusters
  int label = 0;
  for (int i = 0; i < L; i++) {
    for (int j = 0; j < L; j++) {
      if (is_open(i, j) && !is_labeled(i, j)) {
        label++;
        label_site(i, j, label);
        for (int di = -1; di <= 1; di++) {
          for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) {
              continue;
            }
            int ii = i + di;
            int jj = j + dj;
            if (ii >= 0 && ii < L && jj >= 0 && jj < L && is_open(ii, jj)) {
              union_clusters(label, get_label(ii, jj));
            }
          }
        }
      }
    }
  }

  // Print the lattice
  print_lattice();

  // Check if the lattice percolates
  if (percolates()) {
    printf("The lattice percolates.\n");
  } else {
    printf("The lattice does not percolate.\n");
  }

  return 0;
}