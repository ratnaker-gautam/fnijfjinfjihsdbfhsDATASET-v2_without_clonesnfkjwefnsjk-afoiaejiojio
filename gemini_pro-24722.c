//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the serenity of a walk in the park
#define WALK_CALORIES_PER_MINUTE 3.5
#define WALK_STEPS_PER_MINUTE 120

// Define the tranquility of a yoga session
#define YOGA_CALORIES_PER_MINUTE 4.0
#define YOGA_STEPS_PER_MINUTE 0

// Define the mindfulness of a meditation session
#define MEDITATION_CALORIES_PER_MINUTE 1.5
#define MEDITATION_STEPS_PER_MINUTE 0

// Define the joy of a swim
#define SWIM_CALORIES_PER_MINUTE 5.0
#define SWIM_STEPS_PER_MINUTE 0

// Define the user's fitness goals
#define FITNESS_GOAL_CALORIES 2000
#define FITNESS_GOAL_STEPS 10000

int main() {
  // Create a peaceful fitness tracker
  printf("Welcome to your serene fitness tracker.\n");
  printf("Let's embark on a mindful journey towards your fitness goals.\n");

  // Initialize the user's fitness data
  int calories_burned = 0;
  int steps_taken = 0;

  // Create a loop to track the user's fitness activities
  while (calories_burned < FITNESS_GOAL_CALORIES || steps_taken < FITNESS_GOAL_STEPS) {
    // Display the user's current progress
    printf("\nYour current progress:\n");
    printf("Calories burned: %d\n", calories_burned);
    printf("Steps taken: %d\n", steps_taken);

    // Prompt the user to choose an activity
    int activity;
    printf("\nChoose an activity to continue your fitness journey:\n");
    printf("1. Walk in the park\n");
    printf("2. Practice yoga\n");
    printf("3. Meditate\n");
    printf("4. Swim\n");
    printf("5. Exit\n");
    scanf("%d", &activity);

    // Handle the user's chosen activity
    switch (activity) {
      case 1:
        // Calculate the calories burned and steps taken during a walk in the park
        int walk_duration;
        printf("How long would you like to walk for (in minutes)?\n");
        scanf("%d", &walk_duration);
        calories_burned += walk_duration * WALK_CALORIES_PER_MINUTE;
        steps_taken += walk_duration * WALK_STEPS_PER_MINUTE;
        printf("You burned %d calories and took %d steps during your walk.\n", walk_duration * WALK_CALORIES_PER_MINUTE, walk_duration * WALK_STEPS_PER_MINUTE);
        break;
      case 2:
        // Calculate the calories burned and steps taken during a yoga session
        int yoga_duration;
        printf("How long would you like to practice yoga for (in minutes)?\n");
        scanf("%d", &yoga_duration);
        calories_burned += yoga_duration * YOGA_CALORIES_PER_MINUTE;
        steps_taken += yoga_duration * YOGA_STEPS_PER_MINUTE;
        printf("You burned %d calories and took %d steps during your yoga session.\n", yoga_duration * YOGA_CALORIES_PER_MINUTE, yoga_duration * YOGA_STEPS_PER_MINUTE);
        break;
      case 3:
        // Calculate the calories burned and steps taken during a meditation session
        int meditation_duration;
        printf("How long would you like to meditate for (in minutes)?\n");
        scanf("%d", &meditation_duration);
        calories_burned += meditation_duration * MEDITATION_CALORIES_PER_MINUTE;
        steps_taken += meditation_duration * MEDITATION_STEPS_PER_MINUTE;
        printf("You burned %d calories and took %d steps during your meditation session.\n", meditation_duration * MEDITATION_CALORIES_PER_MINUTE, meditation_duration * MEDITATION_STEPS_PER_MINUTE);
        break;
      case 4:
        // Calculate the calories burned and steps taken during a swim
        int swim_duration;
        printf("How long would you like to swim for (in minutes)?\n");
        scanf("%d", &swim_duration);
        calories_burned += swim_duration * SWIM_CALORIES_PER_MINUTE;
        steps_taken += swim_duration * SWIM_STEPS_PER_MINUTE;
        printf("You burned %d calories and took %d steps during your swim.\n", swim_duration * SWIM_CALORIES_PER_MINUTE, swim_duration * SWIM_STEPS_PER_MINUTE);
        break;
      case 5:
        // Exit the fitness tracker
        printf("Thank you for using our fitness tracker. Stay mindful and keep moving!\n");
        return 0;
      default:
        // Handle invalid input
        printf("Invalid input. Please choose a valid activity.\n");
        break;
    }
  }

  // Congratulate the user on achieving their fitness goals
  printf("\nCongratulations! You have achieved your fitness goals.\n");
  printf("You burned a total of %d calories and took a total of %d steps.\n", calories_burned, steps_taken);
  printf("Keep up the great work and enjoy your peaceful fitness journey.\n");

  return 0;
}