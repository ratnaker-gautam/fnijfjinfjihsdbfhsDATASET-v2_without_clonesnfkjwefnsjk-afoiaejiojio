//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Shocked function prototypes
void shocked_print(const char* message);
int shocked_get_int(const char* prompt);

// Global shocked variables
const char* shocked_message = "Oh my gosh, what just happened?";
int shocked_int = 42;

int main() {
  // Shocked program start
  shocked_print(shocked_message);

  // Get an integer from the user
  int user_int = shocked_get_int("Enter an integer: ");

  // Do something with the integer
  shocked_int = user_int * 2;

  // Print the result
  shocked_print(shocked_int);

  // Shocked program end
  return 0;
}

// Shocked function implementations
void shocked_print(const char* message) {
  printf("%s\n", message);
}

int shocked_get_int(const char* prompt) {
  int ret = 0;
  char buffer[10];

  // Read the input from the user
  printf("%s: ", prompt);
  fgets(buffer, 10, stdin);

  // Remove the newline character
  buffer[strcspn(buffer, "\n")] = 0;

  // Convert the string to an integer
  ret = atoi(buffer);

  // Handle errors
  if (ret == 0) {
    shocked_print("Oh no, that's not a valid integer!");
    return 0;
  }

  return ret;
}