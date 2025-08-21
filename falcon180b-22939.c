//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_MESSAGE_LEN 2000

// define the structure for each email recipient
typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} recipient_t;

// define the structure for each email message
typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
    int num_recipients;
    recipient_t recipients[100];
} message_t;

// function to add a recipient to the message
void add_recipient(message_t *msg, char *name, char *email) {
    int i;
    for (i = 0; i < msg->num_recipients; i++) {
        if (strcmp(msg->recipients[i].email, email) == 0) {
            // recipient already exists, do not add again
            return;
        }
    }
    // add new recipient
    strcpy(msg->recipients[msg->num_recipients].name, name);
    strcpy(msg->recipients[msg->num_recipients].email, email);
    msg->num_recipients++;
}

// function to send the message to all recipients
void send_message(message_t *msg) {
    int i;
    for (i = 0; i < msg->num_recipients; i++) {
        printf("Sending message to %s (%s)\n", msg->recipients[i].name, msg->recipients[i].email);
        // TODO: actually send the message using an email library
    }
}

// function to print the list of recipients
void print_recipients(message_t *msg) {
    int i;
    printf("Recipients:\n");
    for (i = 0; i < msg->num_recipients; i++) {
        printf("  %s (%s)\n", msg->recipients[i].name, msg->recipients[i].email);
    }
}

int main() {
    // initialize the message
    message_t msg;
    strcpy(msg.subject, "Test Message");
    strcpy(msg.message, "Hello, world!");
    msg.num_recipients = 0;

    // add some recipients
    add_recipient(&msg, "Alice", "alice@example.com");
    add_recipient(&msg, "Bob", "bob@example.com");

    // print the list of recipients
    printf("Message recipients:\n");
    print_recipients(&msg);

    // send the message
    send_message(&msg);

    return 0;
}