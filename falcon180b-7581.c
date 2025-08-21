//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* name, char* email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }

    strncpy(emails[num_emails].name, name, MAX_NAME_LENGTH);
    strncpy(emails[num_emails].email, email, MAX_EMAIL_LENGTH);

    num_emails++;
}

void remove_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index.\n");
        return;
    }

    num_emails--;

    for (int i = index; i < num_emails; i++) {
        memcpy(&emails[i], &emails[i+1], sizeof(Email));
    }
}

void print_emails() {
    for (int i = 0; i < num_emails; i++) {
        printf("%s <%s>\n", emails[i].name, emails[i].email);
    }
}

int main() {
    add_email("John Doe", "john.doe@example.com");
    add_email("Jane Doe", "jane.doe@example.com");

    print_emails();

    remove_email(1);

    print_emails();

    return 0;
}