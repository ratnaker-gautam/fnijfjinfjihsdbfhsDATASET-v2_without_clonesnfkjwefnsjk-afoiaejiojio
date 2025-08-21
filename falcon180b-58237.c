//Falcon-180B DATASET v1.0 Category: Email Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_SIZE 1024
#define MAX_EMAIL_SUBJECT_LENGTH 80
#define MAX_EMAIL_BODY_LENGTH 600

typedef struct {
    char subject[MAX_EMAIL_SUBJECT_LENGTH];
    char body[MAX_EMAIL_BODY_LENGTH];
} Email;

Email emails[100];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= 100) {
        printf("Error: Email inbox is full.\n");
        return;
    }

    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);

    num_emails++;
}

void print_emails() {
    printf("Subject\tBody\n");
    printf("-------\t-----\n");

    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\n", emails[i].subject, emails[i].body);
    }
}

int main() {
    char input[MAX_EMAIL_SIZE];
    char subject[MAX_EMAIL_SUBJECT_LENGTH];
    char body[MAX_EMAIL_BODY_LENGTH];

    while (fgets(input, MAX_EMAIL_SIZE, stdin)!= NULL) {
        if (input[0] == 'S') { // subject line
            strcpy(subject, input + 2);
            strtok(subject, ":");
        } else if (input[0] == 'B') { // body
            strcpy(body, input + 2);
            strtok(body, ":");
        } else if (input[0] == 'A') { // add email
            add_email(subject, body);
        } else if (input[0] == 'P') { // print emails
            print_emails();
        } else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}