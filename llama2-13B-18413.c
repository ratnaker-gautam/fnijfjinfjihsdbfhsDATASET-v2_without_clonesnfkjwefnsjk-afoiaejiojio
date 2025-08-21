//LLAMA2-13B DATASET v1.0 Category: Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define CHAR_ARRAY_SIZE 20

// Function to generate a random password
void generate_password(char *password) {
  int i, j;
  for (i = 0; i < CHAR_ARRAY_SIZE; i++) {
    password[i] = 'a' + (rand() % 26);
  }
}

// Function to check if two strings are equal
int str_equal(const char *str1, const char *str2) {
  int i;
  for (i = 0; str1[i] == str2[i]; i++) {
    if (str1[i] == '\0') {
      return 1;
    }
  }
  return 0;
}

// Function to print a banner
void print_banner() {
  printf("🌐 C Programming Language 🚀\n");
  printf("💻 Coding like a pro, one line at a time 💡\n");
  printf("🔥 This program is on fire! 🔥\n");
}

int main() {
  // Declare variables
  char password[CHAR_ARRAY_SIZE];
  char repeat_password[CHAR_ARRAY_SIZE];
  int repeat_count = 0;

  // Generate a random password
  generate_password(password);

  // Print the banner
  print_banner();

  // Ask the user to repeat the password
  printf("Enter the password again: ");
  fgets(repeat_password, CHAR_ARRAY_SIZE, stdin);

  // Check if the passwords match
  if (str_equal(password, repeat_password)) {
    printf("Passwords match! 👍\n");
  } else {
    printf("Passwords do not match. 😢\n");
  }

  // Increment the repeat count
  repeat_count++;

  // Check if the user wants to continue
  if (repeat_count < 5) {
    printf("Do you want to continue? (y/n): ");
    char choice = getchar();
    if (choice == 'y' || choice == 'Y') {
      main();
    } else {
      printf("Goodbye! 👋\n");
      exit(0);
    }
  } else {
    printf("You have entered the password incorrectly 5 times. 😠\n");
    exit(1);
  }

  return 0;
}