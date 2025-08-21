//Falcon-180B DATASET v1.0 Category: Email Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char from[MAX_SUBJECT_LENGTH];
    char to[MAX_SUBJECT_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(Email* email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox is full.\n");
        return;
    }
    memcpy(&emails[num_emails], email, sizeof(Email));
    num_emails++;
}

void display_emails() {
    printf("Inbox:\n");
    for (int i = 0; i < num_emails; i++) {
        Email* email = &emails[i];
        printf("%s -> %s (%s)\n%s\n", email->from, email->to, email->subject, email->body);
    }
}

void main() {
    Email email;
    char buffer[MAX_BODY_LENGTH];
    while (fgets(buffer, MAX_BODY_LENGTH, stdin)) {
        if (buffer[0] == 'F' && buffer[1] == 'r' && buffer[2] == 'o' && buffer[3] =='m') {
            char* from = strtok(buffer + 5, " ");
            char* to = strtok(NULL, " ");
            char* subject = strtok(NULL, " ");
            strcpy(email.from, from);
            strcpy(email.to, to);
            strcpy(email.subject, subject);
            while (fgets(buffer, MAX_BODY_LENGTH, stdin)) {
                if (buffer[0] == '.') {
                    strncat(email.body, buffer + 1, MAX_BODY_LENGTH - strlen(email.body) - 1);
                    break;
                }
            }
            email.timestamp = time(NULL);
            add_email(&email);
        }
    }
    display_emails();
}