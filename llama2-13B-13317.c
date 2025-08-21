//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SORRY 0
#define NOT_SORRY 1

int main() {
  int choice;
  char name[50];
  int age;
  float height;

  // Welcome message
  printf("Welcome to the land of creativity! \n");

  // Menu options
  printf("Please choose an option from the following menu:\n");
  printf("1. Create a random name\n");
  printf("2. Calculate your age based on your birthdate\n");
  printf("3. Measure your height in both meters and feet\n");
  printf("4. Generate a random quote\n");
  printf("5. Play a game of chance\n");
  printf("6. Exit\n");

  // Get the user's choice
  scanf("%d", &choice);

  // Process the user's choice
  switch (choice) {
    case 1:
      // Generate a random name
      srand(time(NULL));
      for (int i = 0; i < 50; i++) {
        name[i] = 'a' + (rand() % 26);
      }
      printf("Your random name is: %s\n", name);
      break;

    case 2:
      // Calculate the user's age
      printf("Please enter your birthdate (YYYY-MM-DD): ");
      scanf("%d-%d-%d", &age, &age, &age);
      age = (age * 365 + (rand() % 365)) * 24 * 60 * 60;
      printf("You are %d years old today\n", age);
      break;

    case 3:
      // Measure the user's height
      printf("Please enter your height in feet: ");
      scanf("%f", &height);
      height = height * 0.3048; // Convert feet to meters
      printf("Your height is %f meters and %f feet\n", height, height * 12 / 3);
      break;

    case 4:
      // Generate a random quote
      char quotes[50];
      for (int i = 0; i < 50; i++) {
        quotes[i] = 'a' + (rand() % 26);
      }
      printf("Here's a random quote for you: %s\n", quotes);
      break;

    case 5:
      // Play a game of chance
      int guess = 0;
      int secret = 0;
      do {
        guess = rand() % 2;
        secret = rand() % 2;
        if (guess == secret) {
          printf("You guessed it! The secret number is %d\n", secret);
          break;
        }
        printf("Too bad, try again. The secret number is %d\n", secret);
      } while (guess != secret);
      break;

    case 6:
      // Exit the program
      printf("Goodbye! It was nice having you here in the land of creativity\n");
      return 0;
      break;

    default:
      printf("Invalid choice. Please try again\n");
      break;
  }

  // End of program
  return 0;
}