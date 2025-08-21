//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the strength of a password
int calculate_password_strength(char *password) {
  int strength = 0;

  // Check for password length
  if (strlen(password) >= 8) {
    strength++;
  }

  // Check for uppercase characters
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'A' && password[i] <= 'Z') {
      strength++;
      break;
    }
  }

  // Check for lowercase characters
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'a' && password[i] <= 'z') {
      strength++;
      break;
    }
  }

  // Check for digits
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      strength++;
      break;
    }
  }

  // Check for special characters
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%') {
      strength++;
      break;
    }
  }

  // Check for dictionary words
  FILE *fp = fopen("dictionary.txt", "r");
  if (fp == NULL) {
    perror("Error opening dictionary file");
    exit(1);
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp)) {
    if (strcmp(line, password) == 0) {
      strength--;
      break;
    }
  }

  fclose(fp);

  return strength;
}

// Main function
int main() {
  // Get the password from the user
  char password[1024];
  printf("Enter your password: ");
  scanf("%s", password);

  // Calculate the strength of the password
  int strength = calculate_password_strength(password);

  // Print the strength of the password
  printf("The strength of your password is: %d\n", strength);

  return 0;
}