//Falcon-180B DATASET v1.0 Category: Email Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char from[MAX_SUBJECT_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

int num_emails = 0;
Email emails[MAX_EMAILS];

void add_email(Email* email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Too many emails!\n");
        return;
    }
    memcpy(&emails[num_emails], email, sizeof(Email));
    num_emails++;
}

void print_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index!\n");
        return;
    }
    Email* email = &emails[index];
    printf("From: %s\n", email->from);
    printf("Subject: %s\n", email->subject);
    printf("Body: %s\n", email->body);
    printf("Timestamp: %s\n", ctime(&email->timestamp));
}

int main() {
    Email email;
    char input[MAX_SUBJECT_LENGTH + MAX_BODY_LENGTH];
    while (1) {
        printf("Enter email (subject:body): ");
        fgets(input, sizeof(input), stdin);
        if (strlen(input) == 0) {
            break;
        }
        char* subject = strtok(input, ":");
        char* body = strtok(NULL, ":");
        if (subject == NULL || body == NULL) {
            printf("Error: Invalid email format!\n");
            continue;
        }
        strcpy(email.from, "unknown");
        strcpy(email.subject, subject);
        strcpy(email.body, body);
        time_t now = time(NULL);
        email.timestamp = now;
        add_email(&email);
    }
    printf("Number of emails: %d\n", num_emails);
    for (int i = 0; i < num_emails; i++) {
        print_email(i);
    }
    return 0;
}