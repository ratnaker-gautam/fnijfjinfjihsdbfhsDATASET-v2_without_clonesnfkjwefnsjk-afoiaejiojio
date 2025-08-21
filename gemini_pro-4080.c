//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// The Mind-bending Mailing List Manager

// Our list of subscribers, stored in a dynamic array
char **subscribers = NULL;

// The number of subscribers
int num_subscribers = 0;

// The capacity of the array
int capacity = 0;

// Flags for our operations
enum {
  ADD,
  REMOVE,
  LIST,
  QUIT
};

// Our main function, where the mind-bending begins
int main() {
  // Welcome our users to the madness
  printf("Welcome to the Mind-bending Mailing List Manager!\n");

  // Loop until the user decides to quit
  while (1) {
    // Get the user's command
    char command[20];
    printf("Enter your command (add/remove/list/quit): ");
    scanf("%s", command);

    // Perform the selected operation
    int operation;
    if (strcmp(command, "add") == 0) {
      operation = ADD;
    } else if (strcmp(command, "remove") == 0) {
      operation = REMOVE;
    } else if (strcmp(command, "list") == 0) {
      operation = LIST;
    } else if (strcmp(command, "quit") == 0) {
      operation = QUIT;
    } else {
      // Handle invalid commands with a cryptic message
      printf("Invalid command. Please try again.\n");
      continue;
    }

    // Execute the operation
    switch (operation) {
      case ADD:
        // Add a subscriber to the list
        add_subscriber();
        break;

      case REMOVE:
        // Remove a subscriber from the list
        remove_subscriber();
        break;

      case LIST:
        // List all subscribers
        list_subscribers();
        break;

      case QUIT:
        // Exit the program gracefully
        printf("Farewell, mind-bender!\n");
        return 0;
    }
  }

  // We should never reach this point, but just in case...
  printf("Something unexpected happened. Please try again.\n");
  return 1;
}

// Function to add a subscriber to the list
void add_subscriber() {
  // Check if we need to expand the array
  if (num_subscribers == capacity) {
    // Double the capacity
    capacity *= 2;

    // Reallocate the array
    subscribers = (char **)realloc(subscribers, capacity * sizeof(char *));
  }

  // Get the subscriber's email address
  char email[100];
  printf("Enter the subscriber's email address: ");
  scanf("%s", email);

  // Add the email address to the array
  subscribers[num_subscribers] = (char *)malloc(strlen(email) + 1);
  strcpy(subscribers[num_subscribers], email);

  // Increment the number of subscribers
  num_subscribers++;

  // Confirm the addition
  printf("Subscriber added: %s\n", email);
}

// Function to remove a subscriber from the list
void remove_subscriber() {
  // Get the subscriber's email address
  char email[100];
  printf("Enter the subscriber's email address to remove: ");
  scanf("%s", email);

  // Find the subscriber's index
  int index = -1;
  for (int i = 0; i < num_subscribers; i++) {
    if (strcmp(subscribers[i], email) == 0) {
      index = i;
      break;
    }
  }

  // If the subscriber was found, remove them
  if (index != -1) {
    // Free the subscriber's email address
    free(subscribers[index]);

    // Shift the remaining subscribers down
    for (int i = index + 1; i < num_subscribers; i++) {
      subscribers[i - 1] = subscribers[i];
    }

    // Decrement the number of subscribers
    num_subscribers--;

    // Confirm the removal
    printf("Subscriber removed: %s\n", email);
  } else {
    // Notify the user that the subscriber was not found
    printf("Subscriber not found: %s\n", email);
  }
}

// Function to list all subscribers
void list_subscribers() {
  // If there are no subscribers, display a message
  if (num_subscribers == 0) {
    printf("No subscribers found.\n");
    return;
  }

  // Print the list of subscribers
  printf("Subscribers:\n");
  for (int i = 0; i < num_subscribers; i++) {
    printf("  - %s\n", subscribers[i]);
  }
}