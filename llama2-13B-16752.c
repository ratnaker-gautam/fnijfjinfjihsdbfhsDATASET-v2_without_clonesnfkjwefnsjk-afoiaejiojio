//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: artistic
// A celestial phone book, where the stars are the phone numbers

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 256
#define MAX_NUMBER_LEN 20

// Structure to store a star's information
struct star {
  char name[MAX_NAME_LEN];
  char number[MAX_NUMBER_LEN];
};

// Function to read in the star information
void read_star_info(struct star *stars, int num_stars) {
  int i;
  for (i = 0; i < num_stars; i++) {
    // Read in the star's name
    printf("Enter the name of star %d: ", i + 1);
    fgets(stars[i].name, MAX_NAME_LEN, stdin);

    // Read in the star's number
    printf("Enter the number of star %d: ", i + 1);
    fgets(stars[i].number, MAX_NUMBER_LEN, stdin);
  }
}

// Function to print out the star information
void print_star_info(struct star stars[], int num_stars) {
  int i;
  for (i = 0; i < num_stars; i++) {
    printf("Star %d: %s\n", i + 1, stars[i].name);
    printf("Phone number: %s\n", stars[i].number);
  }
}

int main() {
  // Define the number of stars
  int num_stars = 10;

  // Define the stars array
  struct star stars[num_stars];

  // Read in the star information
  read_star_info(stars, num_stars);

  // Print out the star information
  print_star_info(stars, num_stars);

  return 0;
}