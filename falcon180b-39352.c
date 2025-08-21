//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} subscriber;

void addSubscriber(subscriber *list, int numSubscribers, char *name, char *email) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Sorry, the mailing list is full.\n");
        return;
    }

    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(list[i].email, email) == 0) {
            printf("This email address is already subscribed.\n");
            return;
        }
    }

    strcpy(list[numSubscribers].name, name);
    strcpy(list[numSubscribers].email, email);
    printf("Subscriber added successfully.\n");
    numSubscribers++;
}

void removeSubscriber(subscriber *list, int numSubscribers, char *email) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(list[i].email, email) == 0) {
            memmove(&list[i], &list[i+1], (numSubscribers - i - 1) * sizeof(subscriber));
            numSubscribers--;
            printf("Subscriber removed successfully.\n");
            return;
        }
    }

    printf("This email address is not subscribed.\n");
}

void sendEmail(subscriber *list, int numSubscribers, char *subject, char *message) {
    time_t now = time(NULL);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));

    FILE *file;
    file = fopen("mail.log", "a");

    fprintf(file, "Sent email to %d subscribers at %s\n", numSubscribers, timestamp);
    fprintf(file, "Subject: %s\n", subject);
    fprintf(file, "Message:\n%s\n", message);

    fclose(file);

    printf("Email sent successfully.\n");
}

int main() {
    subscriber list[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    addSubscriber(list, numSubscribers, "John Doe", "john@example.com");
    addSubscriber(list, numSubscribers, "Jane Doe", "jane@example.com");

    sendEmail(list, numSubscribers, "Test Email", "Hello, this is a test email!");

    removeSubscriber(list, numSubscribers, "john@example.com");

    sendEmail(list, numSubscribers, "Another Test Email", "Hello again, this is another test email!");

    return 0;
}