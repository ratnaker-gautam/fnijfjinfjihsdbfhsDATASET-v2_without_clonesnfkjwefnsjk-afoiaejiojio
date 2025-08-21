//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_LINE_LENGTH 100

struct character {
  char name[MAX_NAME_LENGTH];
  int love_interest;
  int alive;
};

int main() {
  // Initialize the characters
  struct character romeo = {"Romeo", 0, 1};
  struct character juliet = {"Juliet", 1, 1};

  // Open the file containing the play
  FILE *file = fopen("romeo_and_juliet.txt", "r");
  if (file == NULL) {
    printf("Error opening file\n");
    return EXIT_FAILURE;
  }

  // Read the file line by line
  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, file)) {
    // Check if the line contains a character's name
    if (strstr(line, romeo.name) != NULL) {
      // Update Romeo's love interest
      romeo.love_interest = juliet.love_interest;
    } else if (strstr(line, juliet.name) != NULL) {
      // Update Juliet's love interest
      juliet.love_interest = romeo.love_interest;
    }

    // Check if the line contains a character's death
    if (strstr(line, "dies") != NULL) {
      // Update the character's alive status
      if (strstr(line, romeo.name) != NULL) {
        romeo.alive = 0;
      } else if (strstr(line, juliet.name) != NULL) {
        juliet.alive = 0;
      }
    }
  }

  // Close the file
  fclose(file);

  // Print the final love interests and alive status of Romeo and Juliet
  printf("Romeo's love interest: %s\n", romeo.love_interest);
  printf("Romeo's alive status: %d\n", romeo.alive);
  printf("Juliet's love interest: %s\n", juliet.love_interest);
  printf("Juliet's alive status: %d\n", juliet.alive);

  return EXIT_SUCCESS;
}