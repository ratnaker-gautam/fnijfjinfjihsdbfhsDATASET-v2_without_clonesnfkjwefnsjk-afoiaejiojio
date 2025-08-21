//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECT_LENGTH 64

typedef struct {
    char *email;
    char *subject;
    char *message;
} email_t;

void init_email(email_t *email) {
    email->email = NULL;
    email->subject = NULL;
    email->message = NULL;
}

void clear_email(email_t *email) {
    free(email->email);
    free(email->subject);
    free(email->message);
}

void get_email(email_t *email, char *prompt) {
    printf("%s", prompt);
    char buffer[MAX_LINE_LENGTH];
    fgets(buffer, MAX_LINE_LENGTH, stdin);
    email->email = strdup(buffer);
}

void get_subject(email_t *email, char *prompt) {
    printf("%s", prompt);
    char buffer[MAX_SUBJECT_LENGTH];
    fgets(buffer, MAX_SUBJECT_LENGTH, stdin);
    email->subject = strdup(buffer);
}

void get_message(email_t *email, char *prompt) {
    printf("%s", prompt);
    char buffer[MAX_LINE_LENGTH];
    fgets(buffer, MAX_LINE_LENGTH, stdin);
    email->message = strdup(buffer);
}

void send_email(email_t *email) {
    // To be implemented
}

int main() {
    email_t email;
    init_email(&email);

    printf("Enter your email address: ");
    get_email(&email, "Email: ");

    printf("Enter your subject: ");
    get_subject(&email, "Subject: ");

    printf("Enter your message: ");
    get_message(&email, "Message: ");

    send_email(&email);

    clear_email(&email);
    return 0;
}