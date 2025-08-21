//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int numSubsribers = 0;

void addSubscriber(char* name, char* email) {
    strcpy(subscribers[numSubsribers].name, name);
    strcpy(subscribers[numSubsribers].email, email);
    numSubsribers++;
}

void removeSubscriber(char* email) {
    int i;
    for (i = 0; i < numSubsribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            numSubsribers--;
            break;
        }
    }
}

void printSubscriberList() {
    int i;
    for (i = 0; i < numSubsribers; i++) {
        printf("%s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
}

void sendEmail(char* subject, char* message, char* from) {
    int i;
    for (i = 0; i < numSubsribers; i++) {
        printf("Sending email to %s <%s>...\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    addSubscriber("John Doe", "john.doe@example.com");
    addSubscriber("Jane Doe", "jane.doe@example.com");
    printSubscriberList();
    removeSubscriber("john.doe@example.com");
    printSubscriberList();
    sendEmail("Test Email", "This is a test email.", "test@example.com");
    return 0;
}