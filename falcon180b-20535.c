//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECTS 100
#define MAX_BODIES 1000

// Structure for a mailing list subscriber
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

// Function prototypes
void addSubscriber(Subscriber* list, int size, char* name, char* email);
void removeSubscriber(Subscriber* list, int size, char* email);
void sendEmail(char* subject, char* body, Subscriber* list, int size);

int main() {
    Subscriber list[10]; // Initialize an empty mailing list with 10 slots
    int size = 0; // Keep track of the number of subscribers

    // Add some subscribers
    addSubscriber(list, size, "John Doe", "johndoe@example.com");
    addSubscriber(list, size, "Jane Doe", "janedoe@example.com");

    // Remove a subscriber
    removeSubscriber(list, size, "johndoe@example.com");

    // Send an email to all remaining subscribers
    sendEmail("Test Email", "Hello, world!", list, size);

    return 0;
}

// Function to add a subscriber to the mailing list
void addSubscriber(Subscriber* list, int size, char* name, char* email) {
    if (size >= 10) {
        printf("Mailing list is full.\n");
        return;
    }

    strncpy(list[size].name, name, MAX_NAME_LENGTH);
    strncpy(list[size].email, email, MAX_EMAIL_LENGTH);

    size++;
}

// Function to remove a subscriber from the mailing list
void removeSubscriber(Subscriber* list, int size, char* email) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(list[i].email, email) == 0) {
            memset(&list[i], 0, sizeof(Subscriber));
            size--;
            break;
        }
    }
}

// Function to send an email to all subscribers
void sendEmail(char* subject, char* body, Subscriber* list, int size) {
    int i;

    printf("Sending email to %d subscribers:\n", size);

    for (i = 0; i < size; i++) {
        printf("To: %s <%s>\n", list[i].name, list[i].email);
    }
}