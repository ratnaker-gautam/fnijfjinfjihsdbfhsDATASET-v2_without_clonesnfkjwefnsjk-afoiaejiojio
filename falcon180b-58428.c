//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a mailing list subscriber
typedef struct {
    char name[50];
    char email[100];
} subscriber;

// Function to add a new subscriber to the list
void addSubscriber(subscriber *list, int *size, char *name, char *email) {
    // Check if the list is full
    if (*size == 100) {
        printf("List is full.\n");
        return;
    }

    // Copy the name and email to the new subscriber
    strcpy(list[*size].name, name);
    strcpy(list[*size].email, email);

    // Increment the size of the list
    (*size)++;
}

// Function to remove a subscriber from the list
void removeSubscriber(subscriber *list, int *size, char *email) {
    // Find the subscriber with the given email
    int i;
    for (i = 0; i < *size; i++) {
        if (strcmp(list[i].email, email) == 0) {
            // Shift the remaining subscribers to fill the gap
            memmove(&list[i], &list[i + 1], sizeof(subscriber) * (*size - i - 1));
            (*size)--;
            return;
        }
    }

    // Subscriber not found
    printf("Subscriber not found.\n");
}

// Function to send an email to all subscribers
void sendEmail(subscriber *list, int size, char *subject, char *message) {
    // Loop through the list and send an email to each subscriber
    int i;
    for (i = 0; i < size; i++) {
        printf("Sending email to %s (%s)\n", list[i].name, list[i].email);
    }
}

// Main function
int main() {
    // Initialize the mailing list
    subscriber list[100];
    int size = 0;

    // Add some subscribers
    addSubscriber(list, &size, "John Doe", "john.doe@example.com");
    addSubscriber(list, &size, "Jane Smith", "jane.smith@example.com");

    // Remove a subscriber
    removeSubscriber(list, &size, "john.doe@example.com");

    // Send an email to all subscribers
    sendEmail(list, size, "Test Email", "Hello, world!");

    return 0;
}