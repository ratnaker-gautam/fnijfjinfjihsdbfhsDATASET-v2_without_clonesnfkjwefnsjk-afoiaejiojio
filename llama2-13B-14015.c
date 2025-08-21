//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a random password
void generate_password(char *password) {
  int i, j, length = 10;
  for (i = 0; i < length; i++) {
    // Generate a random uppercase letter
    j = rand() % 26;
    password[i] = (j + 'A');
  }
  password[length] = '\0';
}

// Function to check if the password is strong
int check_password_strength(char *password) {
  int i, j, score = 0;
  for (i = 0; i < strlen(password); i++) {
    // Check if the character is a letter or number
    if (isalnum(password[i])) {
      // Increase the score
      score++;
    }
  }
  return score;
}

int main() {
  // Prompt the user to enter their name
  printf("Enter your name: ");
  char name[50];
  fgets(name, 50, stdin);

  // Generate a random password
  char password[50];
  generate_password(password);

  // Print the password
  printf("Your password is: %s\n", password);

  // Ask the user to confirm their password
  printf("Confirm your password: ");
  char confirm_password[50];
  fgets(confirm_password, 50, stdin);

  // Check if the passwords match
  if (strcmp(password, confirm_password) != 0) {
    printf("Passwords do not match. Please try again.\n");
    return 1;
  }

  // Check the password strength
  int password_strength = check_password_strength(password);
  printf("Password strength: %d\n", password_strength);

  return 0;
}