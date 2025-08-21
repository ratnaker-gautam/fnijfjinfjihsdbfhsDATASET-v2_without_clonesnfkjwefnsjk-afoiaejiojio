//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: decentralized
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_EMAIL_LEN 256
#define MAX_SUBJECT_LEN 256
#define MAX_MESSAGE_LEN 1024

typedef struct {
    char email[MAX_EMAIL_LEN];
    bool subscribed;
} Member;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
} Message;

Member members[MAX_MEMBERS];
int num_members = 0;

void add_member(const char *email) {
    if (num_members >= MAX_MEMBERS) {
        printf("Error: The mailing list is full.\n");
        return;
    }

    strcpy(members[num_members].email, email);
    members[num_members].subscribed = true;
    num_members++;
}

void remove_member(const char *email) {
    int i;

    for (i = 0; i < num_members; i++) {
        if (strcmp(members[i].email, email) == 0) {
            members[i] = members[num_members - 1];
            num_members--;
            return;
        }
    }

    printf("Error: The specified email address is not on the mailing list.\n");
}

void send_email(const Message *message) {
    int i;

    for (i = 0; i < num_members; i++) {
        if (members[i].subscribed) {
            // Send the email to the member.
        }
    }
}

void receive_email(const char *from, const char *to, const char *subject, const char *message) {
    // Parse the email and add it to the appropriate mailing list.
}

void list_members() {
    int i;

    for (i = 0; i < num_members; i++) {
        printf("%s\n", members[i].email);
    }
}

int main() {
    Message message;

    // Add some members to the mailing list.
    add_member("john.doe@example.com");
    add_member("jane.doe@example.com");

    // Create a message.
    strcpy(message.subject, "Important announcement");
    strcpy(message.message, "This is an important announcement for all members of the mailing list.");

    // Send the message.
    send_email(&message);

    return 0;
}