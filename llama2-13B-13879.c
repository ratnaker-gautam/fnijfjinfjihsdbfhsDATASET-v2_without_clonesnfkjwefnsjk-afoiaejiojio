//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAX_GUESTS 5

// Structure to store guest information
typedef struct {
    char name[MAX_LENGTH];
    char message[MAX_LENGTH];
} guest_t;

// Function to print a welcome message
void welcome_guests(void) {
    printf("Welcome to the most romantic table game ever! \n");
    printf("You are about to embark on a journey of love and adventure. \n");
    printf("Please enter your name and a message to your special someone: ");
}

// Function to handle guest input
void handle_input(guest_t *guests, int num_guests) {
    int i;
    for (i = 0; i < num_guests; i++) {
        printf("Guest %d: ", i + 1);
        fgets(guests[i].name, MAX_LENGTH, stdin);
        fgets(guests[i].message, MAX_LENGTH, stdin);
    }
}

// Function to print the messages
void print_messages(guest_t *guests, int num_guests) {
    int i;
    for (i = 0; i < num_guests; i++) {
        printf("%d: %s", i + 1, guests[i].message);
    }
}

// Main game loop
int main(void) {
    int num_guests = 0;
    guest_t guests[MAX_GUESTS];

    // Welcome guests and handle input
    welcome_guests();
    handle_input(guests, MAX_GUESTS);

    // Print the messages
    print_messages(guests, num_guests);

    return 0;
}