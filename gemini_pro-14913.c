//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int currentYear = 2023;
int minYear = 1900;
int maxYear = 2100;

// Function to generate a random year
int generateRandomYear() {
  int range = maxYear - minYear + 1;
  int randomYear = rand() % range + minYear;
  return randomYear;
}

// Function to simulate time travel
void timeTravel(int year) {
  if (year < minYear || year > maxYear) {
    printf("Error: Invalid year. Please enter a year between %d and %d.\n", minYear, maxYear);
    return;
  }

  // Simulate time travel
  currentYear = year;

  // Display the current year
  printf("You have traveled to the year %d.\n", currentYear);

  // Print some facts about the year
  printf("Some facts about the year %d:\n", currentYear);
  printf(" - US President: ");
  switch (currentYear) {
    case 1900:
      printf("William McKinley");
      break;
    case 2000:
      printf("Bill Clinton");
      break;
    case 2100:
      printf("???");
      break;
    default:
      printf("Unknown");
      break;
  }
  printf("\n - Population: ");
  switch (currentYear) {
    case 1900:
      printf("1.6 billion");
      break;
    case 2000:
      printf("6.1 billion");
      break;
    case 2100:
      printf("11.2 billion");
      break;
    default:
      printf("Unknown");
      break;
  }
  printf("\n - Major event: ");
  switch (currentYear) {
    case 1900:
      printf("Boxer Rebellion");
      break;
    case 2000:
      printf("Y2K scare");
      break;
    case 2100:
      printf("???");
      break;
    default:
      printf("Unknown");
      break;
  }
  printf("\n");
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Welcome the user
  printf("Welcome to the Time Travel Simulator!\n");

  // Get the user's input
  int choice;
  while (1) {
    printf("Enter your choice:\n");
    printf("1. Time travel to a random year\n");
    printf("2. Time travel to a specific year\n");
    printf("3. Exit\n");
    scanf("%d", &choice);

    // Handle the user's choice
    switch (choice) {
      case 1:
        // Generate a random year
        int randomYear = generateRandomYear();
        timeTravel(randomYear);
        break;
      case 2:
        // Get the user's desired year
        int year;
        printf("Enter the year you want to travel to: ");
        scanf("%d", &year);
        timeTravel(year);
        break;
      case 3:
        // Exit the program
        printf("Thank you for using the Time Travel Simulator. Goodbye!\n");
        return 0;
      default:
        // Invalid choice
        printf("Invalid choice. Please enter a number between 1 and 3.\n");
        break;
    }
  }

  return 0;
}