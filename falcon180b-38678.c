//Falcon-180B DATASET v1.0 Category: Email Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 1024

typedef struct {
    char* from;
    char* to;
    char* subject;
    char* message;
} Email;

Email* create_email() {
    Email* email = (Email*)malloc(sizeof(Email));
    if (email == NULL) {
        printf("Error: Failed to allocate memory for email.\n");
        exit(1);
    }
    email->from = NULL;
    email->to = NULL;
    email->subject = NULL;
    email->message = NULL;
    return email;
}

void free_email(Email* email) {
    if (email == NULL) {
        return;
    }
    free(email->from);
    free(email->to);
    free(email->subject);
    free(email->message);
    free(email);
}

void print_email(Email* email) {
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Message:\n%s\n", email->message);
}

Email* parse_email(char* buffer) {
    Email* email = create_email();
    char* line = strtok(buffer, "\r\n");
    while (line!= NULL) {
        if (strcasecmp(line, "From:") == 0) {
            email->from = strdup(line + 6);
        } else if (strcasecmp(line, "To:") == 0) {
            email->to = strdup(line + 4);
        } else if (strcasecmp(line, "Subject:") == 0) {
            email->subject = strdup(line + 9);
        } else {
            email->message = strdup(line);
        }
        line = strtok(NULL, "\r\n");
    }
    return email;
}

void send_email(Email* email) {
    printf("Sending email...\n");
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Message:\n%s\n", email->message);
}

int main() {
    char buffer[MAX_EMAIL_LENGTH];
    Email* email;

    while (fgets(buffer, MAX_EMAIL_LENGTH, stdin)!= NULL) {
        email = parse_email(buffer);
        send_email(email);
        free_email(email);
    }

    return 0;
}