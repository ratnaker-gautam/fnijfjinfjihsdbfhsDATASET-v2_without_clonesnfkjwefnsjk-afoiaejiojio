//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

// Structure to hold user information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} user_info;

// Function to print a message
void print_message(user_info *user, char *message) {
    printf("%s: %s\n", user->name, message);
}

// Function to get user input
user_info get_user_input() {
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character

    printf("Enter your message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    return (user_info) {
        .name = name,
        .message = message
    };
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Create a list of user information
    user_info users[10];
    for (int i = 0; i < 10; i++) {
        users[i] = get_user_input();
    }

    // Print each user's message
    for (int i = 0; i < 10; i++) {
        print_message(&users[i], users[i].message);
    }

    return 0;
}