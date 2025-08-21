//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Yay, our own mailing list manager! Let's get started!

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Structure to hold subscriber details
typedef struct subscriber {
  char name[50];
  char email[50];
  int subscribed;
} subscriber;

// Array to hold our list of subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// Variable to keep track of the number of subscribers
int num_subscribers = 0;

// Function to add a new subscriber
void add_subscriber(char *name, char *email) {
  // Check if we have reached our maximum number of subscribers
  if (num_subscribers >= MAX_SUBSCRIBERS) {
    printf("Whoa! Our mailing list is bursting at the seams! Can't add any more subscribers right now.\n");
    return;
  }

  // Check if the subscriber already exists
  int i;
  for (i = 0; i < num_subscribers; i++) {
    if (strcmp(subscribers[i].email, email) == 0) {
      printf("Hang on! Looks like %s is already a part of our amazing mailing list!\n", name);
      return;
    }
  }

  // Add the new subscriber
  strcpy(subscribers[num_subscribers].name, name);
  strcpy(subscribers[num_subscribers].email, email);
  subscribers[num_subscribers].subscribed = 1;
  num_subscribers++;

  printf("Eureka! %s has joined our exclusive mailing list! Welcome aboard!\n", name);
}

// Function to remove a subscriber
void remove_subscriber(char *email) {
  // Find the subscriber by email
  int i;
  for (i = 0; i < num_subscribers; i++) {
    if (strcmp(subscribers[i].email, email) == 0) {
      break;
    }
  }

  // Check if the subscriber was found
  if (i == num_subscribers) {
    printf("Hmm... seems like %s is not on our mailing list. Nothing to remove here!\n", email);
    return;
  }

  // Remove the subscriber
  subscribers[i] = subscribers[num_subscribers - 1];
  num_subscribers--;

  printf("Poof! %s has left our mailing list. We'll miss their presence dearly!\n", email);
}

// Function to send a broadcast email
void send_broadcast_email(char *subject, char *body) {
  // Loop through all subscribers
  int i;
  for (i = 0; i < num_subscribers; i++) {
    // Check if the subscriber is subscribed
    if (subscribers[i].subscribed) {
      // Send the email to the subscriber
      printf("Sending email to %s (%s):\n", subscribers[i].name, subscribers[i].email);
      printf("Subject: %s\n", subject);
      printf("Body: %s\n", body);
      printf("\n");
    }
  }

  printf("Wow! Our message has reached every corner of our mailing list. Mission accomplished!\n");
}

// Main function to handle user interactions
int main() {
  // Display a welcome message
  printf("Hooray! Welcome to our electrifying mailing list manager!\n");

  // Loop until the user exits
  int choice;
  do {
    // Display the menu options
    printf("\nWhat would you like to do today?\n");
    printf("1. Add a new subscriber\n");
    printf("2. Remove a subscriber\n");
    printf("3. Send a broadcast email\n");
    printf("4. Quit\n");
    printf("Enter your choice: ");

    // Get the user's choice
    scanf("%d", &choice);

    // Perform the selected action
    switch (choice) {
      case 1:
        // Add a new subscriber
        char name[50];
        char email[50];
        printf("Enter the subscriber's name: ");
        scanf(" %[^\n]", name);
        printf("Enter the subscriber's email: ");
        scanf(" %[^\n]", email);
        add_subscriber(name, email);
        break;
      case 2:
        // Remove a subscriber
        char email_to_remove[50];
        printf("Enter the email of the subscriber you want to remove: ");
        scanf(" %[^\n]", email_to_remove);
        remove_subscriber(email_to_remove);
        break;
      case 3:
        // Send a broadcast email
        char subject[50];
        char body[250];
        printf("Enter the subject of the email: ");
        scanf(" %[^\n]", subject);
        printf("Enter the body of the email: ");
        scanf(" %[^\n]", body);
        send_broadcast_email(subject, body);
        break;
      case 4:
        // Quit the program
        printf("See you later! Thanks for using our mailing list manager.\n");
        break;
      default:
        // Invalid choice
        printf("Oops! That's not a valid choice. Please try again.\n");
    }
  } while (choice != 4);

  return 0;
}