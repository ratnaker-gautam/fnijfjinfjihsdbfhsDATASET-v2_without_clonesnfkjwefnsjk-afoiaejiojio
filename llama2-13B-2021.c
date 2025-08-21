//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Brave Adventurer's Logbook

int main() {
  // Open the logbook file
  FILE *logbook = fopen("logbook.txt", "a");

  // Check if the file was opened successfully
  if (logbook == NULL) {
    printf("Error: Could not open logbook file\n");
    return 1;
  }

  // Print a brave header
  printf("Brave Adventurer's Logbook\n");
  printf("-------------------------\n");

  // Ask the user for their name
  printf("What is your name, brave adventurer? ");
  char name[50];
  fgets(name, 50, stdin);

  // Add the name to the logbook
  printf("You have entered: %s\n", name);
  fprintf(logbook, "Brave Adventurer: %s\n", name);

  // Ask the user for their quest
  printf("What is your quest, brave adventurer? ");
  char quest[50];
  fgets(quest, 50, stdin);

  // Add the quest to the logbook
  printf("You have entered: %s\n", quest);
  fprintf(logbook, "Quest: %s\n", quest);

  // Ask the user for their location
  printf("Where are you, brave adventurer? ");
  char location[50];
  fgets(location, 50, stdin);

  // Add the location to the logbook
  printf("You have entered: %s\n", location);
  fprintf(logbook, "Location: %s\n", location);

  // Ask the user for their current time
  struct tm current_time;
  char time_string[50];
  printf("What is your current time, brave adventurer? ");
  fgets(time_string, 50, stdin);

  // Convert the input string to a time_t value
  time_t current_time_value = strptime(time_string, "%H:%M:%S", &current_time);

  // Add the current time to the logbook
  printf("You have entered: %s\n", asctime(localtime(&current_time_value)));
  fprintf(logbook, "Current Time: %s\n", asctime(localtime(&current_time_value)));

  // Close the logbook file
  fclose(logbook);

  return 0;
}