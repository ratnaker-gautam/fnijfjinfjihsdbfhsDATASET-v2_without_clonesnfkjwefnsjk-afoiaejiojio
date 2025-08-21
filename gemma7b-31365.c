//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX_MESSAGES 10

typedef struct Message {
    char sender[20];
    char recipient[20];
    char message[200];
    int read_status;
} Message;

Message messages[MAX_MESSAGES];

int main() {
    int i, j, found = 0;
    char input[20];

    // Initialize the messages array
    for (i = 0; i < MAX_MESSAGES; i++) {
        messages[i].read_status = 0;
    }

    // Start the game loop
    while (1) {
        // Display the list of messages
        for (i = 0; i < MAX_MESSAGES; i++) {
            if (messages[i].read_status == 0) {
                printf("From: %s\n", messages[i].sender);
                printf("To: %s\n", messages[i].recipient);
                printf("Message: %s\n", messages[i].message);
                printf("\n");
            }
        }

        // Get the user's input
        printf("Enter your name: ");
        scanf("%s", input);

        // Search for the user's message
        for (i = 0; i < MAX_MESSAGES; i++) {
            if (strcmp(messages[i].recipient, input) == 0) {
                found = 1;
                messages[i].read_status = 1;
                printf("Your message: %s\n", messages[i].message);
                break;
            }
        }

        // If the user's message was not found, display an error message
        if (!found) {
            printf("No messages found.\n");
        }

        // Prompt the user to continue or quit
        printf("Press any key to continue or enter 'q' to quit: ");
        scanf("%s", input);

        // Check if the user wants to quit
        if (strcmp(input, "q") == 0) {
            break;
        }
    }

    return 0;
}