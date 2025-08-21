//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100

int main() {
  // Define a function to handle errors
  void handle_error(char *message) {
    printf("OOPS! %s\n", message);
    sleep(1);  // Pause for a second to add some drama
    getchar();  // Discard the pressed enter key
    system("clear");  // Clear the screen for a fresh start
    printf("Try again, brave adventurer! \n");
  }

  // Define a function to get user input
  int get_user_input(char *prompt, int *result) {
    printf("%s", prompt);
    char user_input[100];
    fgets(user_input, 100, stdin);
    *result = atoi(user_input);
    return user_input[0] == '\n';  // Check if the user pressed enter
  }

  // Define a function to validate user input
  int validate_input(int age) {
    if (age < 18) {
      handle_error("You must be at least 18 years old to continue.");
      return 0;  // Return failure
    } else if (age > MAX_AGE) {
      handle_error("You are too old to continue.");
      return 0;  // Return failure
    } else {
      return 1;  // Return success
    }
  }

  // Get the user's name
  char name[MAX_NAME_LENGTH];
  if (!get_user_input("What is your name? ", &name[0])) {
    handle_error("Failed to get your name.");
    return 1;  // Return failure
  }

  // Get the user's age
  int age;
  if (!get_user_input("How old are you? ", &age)) {
    handle_error("Failed to get your age.");
    return 1;  // Return failure
  }

  // Validate the user's age
  if (!validate_input(age)) {
    handle_error("Invalid age.");
    return 1;  // Return failure
  }

  // Success! Welcome to the adventure!
  printf("Hello, %s! You are %d years old.\n", name, age);
  system("pause");  // Pause the program to allow the user to read the message

  return 0;  // Return success
}