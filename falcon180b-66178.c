//Falcon-180B DATASET v1.0 Category: Email Client ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 1024

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *from, char *to, char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: maximum number of emails reached.\n");
        return;
    }
    strcpy(emails[num_emails].from, from);
    strcpy(emails[num_emails].to, to);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    num_emails++;
}

void print_emails() {
    printf("From\tTo\tSubject\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\n", emails[i].from, emails[i].to, emails[i].subject);
    }
}

void sort_emails() {
    for (int i = 0; i < num_emails - 1; i++) {
        for (int j = i + 1; j < num_emails; j++) {
            if (strcmp(emails[i].from, emails[j].from) > 0) {
                Email temp = emails[i];
                emails[i] = emails[j];
                emails[j] = temp;
            }
        }
    }
}

int main() {
    add_email("john@example.com", "jane@example.com", "Hello!", "How are you?");
    add_email("bob@example.com", "alice@example.com", "Meeting", "Let's meet at 2 PM.");
    sort_emails();
    print_emails();
    return 0;
}