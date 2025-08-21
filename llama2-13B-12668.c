//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 100
#define MAX_NAME_LENGTH 20

// Define a struct to hold the name and message of the sender
typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_LINE_LENGTH];
} sender_t;

// Function to read a line from the user and store it in the sender struct
void read_message(sender_t *sender) {
    printf("Please enter your name: ");
    fgets(sender->name, MAX_NAME_LENGTH, stdin);
    printf("Please enter your message: ");
    fgets(sender->message, MAX_LINE_LENGTH, stdin);
}

// Function to print the name and message of the sender
void print_message(sender_t sender) {
    printf("%s says: %s\n", sender.name, sender.message);
}

int main() {
    // Create a sender struct
    sender_t sender;

    // Read the name and message of the sender
    read_message(&sender);

    // Print the name and message of the sender
    print_message(sender);

    // Get the current time and append it to the message
    time_t now = time(NULL);
    struct tm *time_info = localtime(&now);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%I:%M %p", time_info);
    sender.message[strlen(sender.message)] = '\0';
    strncat(sender.message, timestamp, sizeof(sender.message) - strlen(sender.message));

    // Print the updated message
    print_message(sender);

    return 0;
}