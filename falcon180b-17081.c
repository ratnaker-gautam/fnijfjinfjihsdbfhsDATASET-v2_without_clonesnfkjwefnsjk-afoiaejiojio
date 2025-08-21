//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for mailing list
typedef struct {
    char name[50];
    char email[100];
    int subscribed;
} Subscriber;

// Function to add subscriber to mailing list
void addSubscriber(Subscriber* list, int size, char* name, char* email) {
    if (size == 0) {
        printf("Mailing list is full.\n");
        return;
    }

    strcpy(list[size - 1].name, name);
    strcpy(list[size - 1].email, email);
    list[size - 1].subscribed = 1;

    printf("Subscriber added: %s (%s)\n", name, email);
}

// Function to remove subscriber from mailing list
void removeSubscriber(Subscriber* list, int size, char* email) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(list[i].email, email) == 0) {
            list[i].subscribed = 0;
            printf("Subscriber removed: %s (%s)\n", list[i].name, email);
            return;
        }
    }

    printf("Subscriber not found.\n");
}

// Function to send email to all subscribers
void sendEmail(Subscriber* list, int size, char* subject, char* message) {
    int i;
    for (i = 0; i < size; i++) {
        if (list[i].subscribed == 1) {
            printf("Sending email to %s (%s)\n", list[i].name, list[i].email);
        }
    }
}

// Main function
int main() {
    Subscriber list[10];
    int size = 0;

    // Initialize mailing list with default subscriber
    strcpy(list[0].name, "Sherlock Holmes");
    strcpy(list[0].email, "sherlock@holmes.com");
    list[0].subscribed = 1;
    size++;

    // Add more subscribers
    addSubscriber(list, size, "Dr. John Watson", "john@watson.com");
    addSubscriber(list, size, "Professor Moriarty", "moriarty@evil.com");

    // Remove a subscriber
    removeSubscriber(list, size, "moriarty@evil.com");

    // Send email to all subscribers
    sendEmail(list, size, "Case Update", "We have a new case, meet me at 221B Baker Street.");

    return 0;
}