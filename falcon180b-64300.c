//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* name, char* email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached. ");
        return;
    }
    strcpy(emails[num_emails].name, name);
    strcpy(emails[num_emails].email, email);
    num_emails++;
}

void print_emails() {
    printf("Name\tEmail\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\n", emails[i].name, emails[i].email);
    }
}

void sort_emails() {
    for (int i = 0; i < num_emails - 1; i++) {
        for (int j = i + 1; j < num_emails; j++) {
            if (strcmp(emails[i].name, emails[j].name) > 0) {
                Email temp = emails[i];
                emails[i] = emails[j];
                emails[j] = temp;
            }
        }
    }
}

int main() {
    add_email("John Doe", "johndoe@example.com");
    add_email("Jane Doe", "janedoe@example.com");
    add_email("Bob Smith", "bobsmith@example.com");
    add_email("Alice Johnson", "alicejohnson@example.com");
    sort_emails();
    print_emails();
    return 0;
}