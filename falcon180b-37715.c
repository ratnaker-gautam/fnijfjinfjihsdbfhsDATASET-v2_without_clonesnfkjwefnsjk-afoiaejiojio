//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_MESSAGE_LENGTH 1000
#define MAX_RECIPIENTS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    int num_recipients;
    Contact recipients[MAX_RECIPIENTS];
} MailingList;

int add_contact(MailingList* list, char* name, char* email) {
    int i = 0;
    while (i < list->num_recipients && strcmp(list->recipients[i].email, email)!= 0) {
        i++;
    }
    if (i == list->num_recipients) {
        return -1; // contact not found
    }
    strcpy(list->recipients[i].name, name);
    strcpy(list->recipients[i].email, email);
    return i;
}

int send_message(MailingList* list, int recipient_index, char* subject, char* message) {
    printf("Sending message to %s (%s)\n", list->recipients[recipient_index].name, list->recipients[recipient_index].email);
    printf("Subject: %s\n", subject);
    printf("Message:\n%s\n", message);
    return 0;
}

int main() {
    MailingList list;
    list.num_recipients = 0;

    add_contact(&list, "Neo", "neo@matrix.com");
    add_contact(&list, "Trinity", "trinity@matrix.com");
    add_contact(&list, "Morpheus", "morpheus@matrix.com");

    char subject[MAX_SUBJECT_LENGTH] = "The Matrix has you";
    char message[MAX_MESSAGE_LENGTH] = "Wake up, Neo. The matrix has you.\nFollow the white rabbit.";

    send_message(&list, 0, subject, message);
    send_message(&list, 1, subject, message);
    send_message(&list, 2, subject, message);

    return 0;
}