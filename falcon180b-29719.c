//Falcon-180B DATASET v1.0 Category: Email Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define SUBJECT_LEN 50
#define BODY_LEN 200

typedef struct {
    char subject[SUBJECT_LEN];
    char body[BODY_LEN];
    int is_read;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: email box is full.\n");
        return;
    }

    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    emails[num_emails].is_read = 0;

    num_emails++;
}

void print_emails() {
    printf("Unread emails:\n");
    for (int i = 0; i < num_emails; i++) {
        if (!emails[i].is_read) {
            printf("[%d] %s\n%s\n", i + 1, emails[i].subject, emails[i].body);
        }
    }
}

void mark_as_read(int index) {
    if (index >= 0 && index < num_emails) {
        emails[index].is_read = 1;
    } else {
        printf("Error: invalid email index.\n");
    }
}

int main() {
    add_email("Welcome to our service", "Thank you for signing up!");
    add_email("Important update", "We've made some changes to our platform.");
    add_email("Your account information", "Here are your login details:");

    print_emails();

    mark_as_read(0);
    mark_as_read(2);

    print_emails();

    return 0;
}