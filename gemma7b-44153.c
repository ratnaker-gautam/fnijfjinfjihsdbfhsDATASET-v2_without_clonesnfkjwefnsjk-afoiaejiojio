//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LENGTH 255

void main() {

  char pass[MAX_PASS_LENGTH];
  int i, strength = 0, valid = 0;
  FILE *fp;

  // Open the post-apocalyptic passphrase file
  fp = fopen("passphrase.txt", "r");

  // Check if the file is open
  if (fp == NULL) {
    perror("Error opening file");
    return;
  }

  // Get the passphrase from the user
  printf("Enter your passphrase: ");
  fgets(pass, MAX_PASS_LENGTH, stdin);

  // Remove the newline character from the passphrase
  pass[strcspn(pass, "\n")] = '\0';

  // Check the passphrase strength
  for (i = 0; i < strlen(pass); i++) {
    if (pass[i] >= 'a' && pass[i] <= 'z') {
      strength++;
    } else if (pass[i] >= 'A' && pass[i] <= 'Z') {
      strength++;
    } else if (pass[i] >= '0' && pass[i] <= '9') {
      strength++;
    } else if (pass[i] == '$' || pass[i] == '#' || pass[i] == '%') {
      strength++;
    }
  }

  // Check if the passphrase is valid
  if (strength >= 3) {
    valid = 1;
  }

  // Print the passphrase strength
  if (valid) {
    printf("Your passphrase is strong.\n");
  } else {
    printf("Your passphrase is weak.\n");
  }

  // Close the file
  fclose(fp);

  return;
}