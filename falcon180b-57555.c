//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct subscriber {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[100];
int num_subscribers = 0;

void add_subscriber(char* name, char* email) {
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

int find_subscriber(char* email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void send_email(char* to, char* subject, char* message) {
    printf("Sending email to %s with subject '%s'...\n", to, subject);
    printf("Message:\n%s\n", message);
}

int main() {
    add_subscriber("Alice", "alice@example.com");
    add_subscriber("Bob", "bob@example.com");
    add_subscriber("Charlie", "charlie@example.com");

    char* from = "you@example.com";
    char* subject = "Happy Birthday!";
    char* message = "Dear Alice,\n\nHappy birthday! We hope you have a wonderful day.\n\nBest regards,\nThe Mailing List Team";
    send_email(subscribers[0].email, subject, message);

    subject = "Meeting Reminder";
    message = "Hi Bob,\n\nJust a quick reminder that our meeting is tomorrow at 10am.\n\nSee you then!\nAlice";
    send_email(subscribers[1].email, subject, message);

    subject = "Invitation to Party";
    message = "Hey Charlie,\n\nWe're having a party next Friday and would love for you to come! It's going to be a blast.\n\nLet us know if you can make it.\n\nCheers,\nBob";
    send_email(subscribers[2].email, subject, message);

    return 0;
}