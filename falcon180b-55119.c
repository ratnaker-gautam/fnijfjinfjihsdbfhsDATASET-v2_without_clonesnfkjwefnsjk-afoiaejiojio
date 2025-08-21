//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 64
#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 1024

// struct to hold mailing list data
typedef struct mailing_list {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} mailing_list_t;

// function to add a new subscriber to the mailing list
void add_subscriber(mailing_list_t *list, int count, char *name, char *email) {
    strcpy(list[count].name, name);
    strcpy(list[count].email, email);
}

// function to remove a subscriber from the mailing list
void remove_subscriber(mailing_list_t *list, int count, char *email) {
    int i;
    for (i = 0; i < count; i++) {
        if (!strcmp(list[i].email, email)) {
            memmove(&list[i], &list[i+1], sizeof(mailing_list_t) * (count - i - 1));
            count--;
            break;
        }
    }
}

// function to send an email to all subscribers
void send_email(mailing_list_t *list, int count, char *subject, char *body) {
    int i;
    for (i = 0; i < count; i++) {
        printf("Sending email to %s (%s)\n", list[i].name, list[i].email);
    }
}

// main function
int main() {
    mailing_list_t list[100];
    int count = 0;

    // add some subscribers
    add_subscriber(list, count, "John Doe", "johndoe@example.com");
    add_subscriber(list, count, "Jane Doe", "janedoe@example.com");

    // remove a subscriber
    remove_subscriber(list, count, "johndoe@example.com");

    // send an email to all subscribers
    send_email(list, count, "Test Email", "This is a test email sent to all subscribers.");

    return 0;
}