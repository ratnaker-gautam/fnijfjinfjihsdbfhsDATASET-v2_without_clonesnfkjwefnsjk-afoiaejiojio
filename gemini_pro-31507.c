//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 64

// Function to check if the password is strong
int check_password_strength(char *password) {
  int score = 0;

  // Check the length of the password
  if (strlen(password) < MIN_LENGTH) {
    score -= 10;
  } else if (strlen(password) > MAX_LENGTH) {
    score -= 5;
  }

  // Check for uppercase and lowercase characters
  int has_uppercase = 0;
  int has_lowercase = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= 'A' && password[i] <= 'Z') {
      has_uppercase = 1;
    } else if (password[i] >= 'a' && password[i] <= 'z') {
      has_lowercase = 1;
    }
  }
  if (!has_uppercase) {
    score -= 5;
  }
  if (!has_lowercase) {
    score -= 5;
  }

  // Check for digits
  int has_digit = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '0' && password[i] <= '9') {
      has_digit = 1;
    }
  }
  if (!has_digit) {
    score -= 5;
  }

  // Check for special characters
  int has_special_character = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (password[i] >= '!' && password[i] <= '/') {
      has_special_character = 1;
    } else if (password[i] >= ':' && password[i] <= '@') {
      has_special_character = 1;
    } else if (password[i] >= '[' && password[i] <= '`') {
      has_special_character = 1;
    } else if (password[i] >= '{' && password[i] <= '~') {
      has_special_character = 1;
    }
  }
  if (!has_special_character) {
    score -= 5;
  }

  // Return the score
  return score;
}

// Function to get the password strength message
char *get_password_strength_message(int score) {
  if (score < 0) {
    return "Very Weak";
  } else if (score < 20) {
    return "Weak";
  } else if (score < 40) {
    return "Fair";
  } else if (score < 60) {
    return "Good";
  } else if (score < 80) {
    return "Strong";
  } else {
    return "Very Strong";
  }
}

// Main function
int main() {
  // Get the password from the user
  char password[MAX_LENGTH + 1];
  printf("Enter your password: ");
  scanf("%s", password);

  // Check the password strength
  int score = check_password_strength(password);

  // Get the password strength message
  char *message = get_password_strength_message(score);

  // Print the password strength
  printf("Your password strength is: %s\n", message);

  return 0;
}