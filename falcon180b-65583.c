//Falcon-180B DATASET v1.0 Category: Email Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_EMAIL_LENGTH 256

typedef struct {
    char *subject;
    char *body;
    int attachments;
    char *sender;
    char *recipient;
} Email;

Email *parse_email(char *line) {
    char *subject_start = strstr(line, "Subject:");
    char *body_start = strstr(line, "\r\n\r\n");
    char *sender_start = strstr(line, "From:");
    char *recipient_start = strstr(line, "To:");

    if (!subject_start ||!body_start ||!sender_start ||!recipient_start) {
        return NULL;
    }

    Email *email = malloc(sizeof(Email));
    email->subject = malloc(MAX_LINE_LENGTH);
    email->body = malloc(MAX_LINE_LENGTH);
    email->sender = malloc(MAX_LINE_LENGTH);
    email->recipient = malloc(MAX_LINE_LENGTH);

    strncpy(email->subject, subject_start + 9, MAX_LINE_LENGTH);
    strncpy(email->body, body_start + 5, MAX_LINE_LENGTH);
    strncpy(email->sender, sender_start + 6, MAX_LINE_LENGTH);
    strncpy(email->recipient, recipient_start + 5, MAX_LINE_LENGTH);

    return email;
}

void print_email(Email *email) {
    printf("Subject: %s\n", email->subject);
    printf("Sender: %s\n", email->sender);
    printf("Recipient: %s\n", email->recipient);
    printf("Attachments: %d\n", email->attachments);
    printf("Body:\n%s", email->body);
}

void free_email(Email *email) {
    free(email->subject);
    free(email->body);
    free(email->sender);
    free(email->recipient);
    free(email);
}

int main() {
    FILE *inbox;
    char line[MAX_LINE_LENGTH];
    Email *email;

    inbox = fopen("inbox.txt", "r");
    if (!inbox) {
        printf("Error opening inbox.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inbox)) {
        email = parse_email(line);
        if (email) {
            print_email(email);
            free_email(email);
        }
    }

    fclose(inbox);
    return 0;
}