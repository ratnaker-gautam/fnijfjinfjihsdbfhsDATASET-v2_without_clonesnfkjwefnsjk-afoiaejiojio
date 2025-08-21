//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000

typedef struct {
    char name[50];
    char email[100];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* name, char* email) {
    strcpy(emails[num_emails].name, name);
    strcpy(emails[num_emails].email, email);
    num_emails++;
}

void remove_email(char* email) {
    int i;
    for (i = 0; i < num_emails; i++) {
        if (strcmp(emails[i].email, email) == 0) {
            memmove(&emails[i], &emails[i+1], sizeof(Email) * (num_emails - i - 1));
            num_emails--;
            break;
        }
    }
}

void print_emails() {
    int i;
    for (i = 0; i < num_emails; i++) {
        printf("%s <%s>\n", emails[i].name, emails[i].email);
    }
}

int main() {
    add_email("John Doe", "john.doe@example.com");
    add_email("Jane Smith", "jane.smith@example.com");
    add_email("Bob Johnson", "bob.johnson@example.com");

    print_emails();

    remove_email("john.doe@example.com");

    print_emails();

    return 0;
}