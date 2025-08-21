//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_NAME_LEN 64
#define MAX_EMAIL_LEN 256
#define MAX_SUBJECT_LEN 256
#define MAX_MESSAGE_LEN 1024
#define MAX_RECIPIENTS 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} recipient_t;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
    recipient_t recipients[MAX_RECIPIENTS];
    int num_recipients;
} message_t;

void add_recipient(recipient_t *recipient) {
    printf("Enter name: ");
    scanf("%63s", recipient->name);
    printf("Enter email: ");
    scanf("%254s", recipient->email);
}

void add_message(message_t *message) {
    printf("Enter subject: ");
    scanf("%255s", message->subject);
    printf("Enter message: ");
    fgets(message->message, MAX_MESSAGE_LEN, stdin);
    message->message[strcspn(message->message, "\n")] = '\0';
    printf("Enter number of recipients: ");
    scanf("%d", &message->num_recipients);
    for (int i = 0; i < message->num_recipients; i++) {
        add_recipient(&message->recipients[i]);
    }
}

void send_message(message_t *message) {
    for (int i = 0; i < message->num_recipients; i++) {
        char to[MAX_EMAIL_LEN];
        snprintf(to, MAX_EMAIL_LEN, "%s", message->recipients[i].email);
        char from[MAX_EMAIL_LEN];
        snprintf(from, MAX_EMAIL_LEN, "sender@example.com");
        char subject[MAX_SUBJECT_LEN];
        snprintf(subject, MAX_SUBJECT_LEN, "%s", message->subject);
        char message_body[MAX_MESSAGE_LEN];
        snprintf(message_body, MAX_MESSAGE_LEN, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s", from, to, subject, message->message);
        FILE *mail_file = fopen("mail.txt", "a");
        fprintf(mail_file, "%s", message_body);
        fclose(mail_file);
        printf("Sent message to %s\n", message->recipients[i].name);
    }
}

int main() {
    message_t message;
    add_message(&message);
    send_message(&message);
    return 0;
}