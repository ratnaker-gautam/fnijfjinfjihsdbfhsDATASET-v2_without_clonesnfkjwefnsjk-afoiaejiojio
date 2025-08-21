//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the Juliet and Romeo structures
typedef struct {
  char *name;
  char *passphrase;
} Juliet;

typedef struct {
  char *name;
  char *passphrase;
} Romeo;

// Define the intrusion detection function
bool intrusion_detection(Juliet juliet, Romeo romeo) {
  // Check if either Juliet or Romeo's name or passphrase is empty
  if (strlen(juliet.name) == 0 || strlen(juliet.passphrase) == 0 || strlen(romeo.name) == 0 || strlen(romeo.passphrase) == 0) {
    return true;
  }

  // Check if Juliet's name and passphrase match
  if (strcmp(juliet.name, "Juliet") != 0 || strcmp(juliet.passphrase, "it_is_the_east_and_juliet_is_the_sun") != 0) {
    return true;
  }

  // Check if Romeo's name and passphrase match
  if (strcmp(romeo.name, "Romeo") != 0 || strcmp(romeo.passphrase, "but_soft_what_light_through_yonder_window_breaks") != 0) {
    return true;
  }

  // If all checks pass, return false
  return false;
}

int main() {
  // Create Juliet and Romeo
  Juliet juliet = {"Juliet", "it_is_the_east_and_juliet_is_the_sun"};
  Romeo romeo = {"Romeo", "but_soft_what_light_through_yonder_window_breaks"};

  // Check for intrusion
  bool intrusion = intrusion_detection(juliet, romeo);

  // Print the result
  if (intrusion) {
    printf("Intrusion detected!\n");
  } else {
    printf("No intrusion detected.\n");
  }

  return 0;
}