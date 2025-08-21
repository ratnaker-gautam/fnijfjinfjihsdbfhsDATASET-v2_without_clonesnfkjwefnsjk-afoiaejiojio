//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of activities that can be tracked
#define MAX_ACTIVITIES 10

// Define the structure of an activity
typedef struct {
  char *name;
  int duration;
  int calories_burned;
} activity_t;

// Define the array of activities
activity_t activities[MAX_ACTIVITIES];

// Define the number of activities tracked
int num_activities = 0;

// Define the menu options
enum menu_options {
  MENU_OPTION_ADD_ACTIVITY,
  MENU_OPTION_REMOVE_ACTIVITY,
  MENU_OPTION_VIEW_ACTIVITIES,
  MENU_OPTION_QUIT
};

// Function to add an activity to the tracker
void add_activity(char *name, int duration, int calories_burned) {
  // Check if the maximum number of activities has been reached
  if (num_activities >= MAX_ACTIVITIES) {
    printf("Error: Maximum number of activities reached.\n");
    return;
  }

  // Allocate memory for the activity name
  activities[num_activities].name = malloc(strlen(name) + 1);

  // Copy the activity name into the array
  strcpy(activities[num_activities].name, name);

  // Set the activity duration
  activities[num_activities].duration = duration;

  // Set the calories burned
  activities[num_activities].calories_burned = calories_burned;

  // Increment the number of activities tracked
  num_activities++;
}

// Function to remove an activity from the tracker
void remove_activity(int index) {
  // Check if the index is valid
  if (index < 0 || index >= num_activities) {
    printf("Error: Invalid index.\n");
    return;
  }

  // Free the memory for the activity name
  free(activities[index].name);

  // Shift the remaining activities down one index
  for (int i = index; i < num_activities - 1; i++) {
    activities[i] = activities[i + 1];
  }

  // Decrement the number of activities tracked
  num_activities--;
}

// Function to view the activities in the tracker
void view_activities() {
  // Loop through the activities and print their details
  for (int i = 0; i < num_activities; i++) {
    printf("Activity %d:\n", i + 1);
    printf("  Name: %s\n", activities[i].name);
    printf("  Duration: %d minutes\n", activities[i].duration);
    printf("  Calories burned: %d\n", activities[i].calories_burned);
  }
}

// Function to get the user's input
int get_input(int min, int max) {
  int input;

  // Loop until the user enters a valid input
  while (1) {
    printf("Enter your choice (%d-%d): ", min, max);
    scanf("%d", &input);

    if (input >= min && input <= max) {
      break;
    } else {
      printf("Invalid input. Please try again.\n");
    }
  }

  return input;
}

// Main function
int main() {
  // Initialize the array of activities
  memset(activities, 0, sizeof(activities));

  // Main loop
  while (1) {
    // Display the menu
    printf("Fitness Tracker\n");
    printf("1. Add activity\n");
    printf("2. Remove activity\n");
    printf("3. View activities\n");
    printf("4. Quit\n");

    // Get the user's choice
    int choice = get_input(1, 4);

    // Handle the user's choice
    switch (choice) {
      case MENU_OPTION_ADD_ACTIVITY:
        // Get the activity details from the user
        char name[100];
        int duration, calories_burned;
        printf("Enter the activity name: ");
        scanf("%s", name);
        printf("Enter the activity duration (in minutes): ");
        scanf("%d", &duration);
        printf("Enter the calories burned: ");
        scanf("%d", &calories_burned);

        // Add the activity to the tracker
        add_activity(name, duration, calories_burned);

        break;

      case MENU_OPTION_REMOVE_ACTIVITY:
        // Get the index of the activity to remove from the user
        int index;
        printf("Enter the index of the activity to remove: ");
        scanf("%d", &index);

        // Remove the activity from the tracker
        remove_activity(index);

        break;

      case MENU_OPTION_VIEW_ACTIVITIES:
        // View the activities in the tracker
        view_activities();

        break;

      case MENU_OPTION_QUIT:
        // Quit the program
        printf("Quitting Fitness Tracker.\n");
        return 0;

      default:
        // Invalid choice
        printf("Invalid choice. Please try again.\n");
    }
  }

  return 0;
}