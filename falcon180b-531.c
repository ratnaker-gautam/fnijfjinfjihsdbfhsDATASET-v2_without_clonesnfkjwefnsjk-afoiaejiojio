//Falcon-180B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 1000
#define MAX_RECIPIENTS 10

typedef struct {
    char name[50];
    char email[100];
} recipient;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
    int num_recipients;
    recipient recipients[MAX_RECIPIENTS];
} email;

void read_recipients(email* e) {
    char line[100];
    int i = 0;

    printf("Enter recipients (name email):\n");
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        if (i >= MAX_RECIPIENTS) {
            printf("Too many recipients!\n");
            exit(1);
        }
        char* name = strtok(line, " ");
        char* email_str = strtok(NULL, " ");

        if (name == NULL || email_str == NULL) {
            printf("Invalid input.\n");
            exit(1);
        }

        strcpy(e->recipients[i].name, name);
        strcpy(e->recipients[i].email, email_str);

        i++;
    }

    e->num_recipients = i;
}

void send_email(email* e) {
    char subject[MAX_SUBJECT_LEN + 1];
    char body[MAX_BODY_LEN + 1];

    strcpy(subject, e->subject);
    strcpy(body, e->body);

    printf("Sending email...\n");
    for (int i = 0; i < e->num_recipients; i++) {
        printf("Sending to %s (%s)...\n", e->recipients[i].name, e->recipients[i].email);
    }
}

int main() {
    email e;

    printf("Enter subject:\n");
    fgets(e.subject, sizeof(e.subject), stdin);

    printf("Enter body:\n");
    fgets(e.body, sizeof(e.body), stdin);

    read_recipients(&e);

    send_email(&e);

    return 0;
}