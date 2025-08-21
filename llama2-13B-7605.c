//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

#define MAX_NAME_LENGTH 20
#define MAX_GUESTS 10

// Structure to store guest information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[100];
} guest_t;

// Function to generate a random message for each guest
void generate_message(guest_t *guests, int num_guests) {
    int i;
    for (i = 0; i < num_guests; i++) {
        srand(time(NULL));
        guests[i].message[0] = 'L'; // Love letter
        for (int j = 1; j < 100; j++) {
            guests[i].message[j] = 'e'; // Eternal love
        }
        guests[i].message[99] = '\0'; // Null terminate
    }
}

// Function to print the messages for each guest
void print_messages(guest_t *guests, int num_guests) {
    int i;
    for (i = 0; i < num_guests; i++) {
        printf("Guest %d says: %s\n", i + 1, guests[i].message);
    }
}

// Function to handle user input and update the game state
void handle_input(guest_t *guests, int num_guests) {
    int choice;
    char name[MAX_NAME_LENGTH];

    // Print the current state of the game
    printf("Welcome to the Romantic Gathering!\n");
    print_messages(guests, num_guests);

    // Get the user's input
    printf("Please choose a guest to talk to (1-10): ");
    scanf("%d", &choice);

    // Check if the user has chosen a valid guest
    if (choice > 0 && choice <= num_guests) {
        // Get the name of the chosen guest
        printf("What is your message to %s? ", guests[choice - 1].name);
        fgets(name, MAX_NAME_LENGTH, stdin);

        // Update the guest's message with the user's input
        strcpy(guests[choice - 1].message, name);

        // Print the updated messages for all guests
        print_messages(guests, num_guests);
    } else {
        printf("Invalid choice. Please try again.\n");
    }
}

int main() {
    int num_guests = 10;
    guest_t guests[num_guests];

    // Initialize the guests' names and messages
    for (int i = 0; i < num_guests; i++) {
        guests[i].name[0] = '\0';
        guests[i].message[0] = '\0';
    }

    // Generate a random message for each guest
    generate_message(guests, num_guests);

    // Print the initial state of the game
    print_messages(guests, num_guests);

    while (TRUE) {
        handle_input(guests, num_guests);
    }

    return 0;
}