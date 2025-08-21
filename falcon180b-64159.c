//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
        printf("Error: Mailing list is full.\n");
        return;
    }

    strcpy(emails[num_emails].name, name);
    strcpy(emails[num_emails].email, email);

    num_emails++;
}

void print_emails() {
    printf("Mailing list:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s <%s>\n", emails[i].name, emails[i].email);
    }
}

int main() {
    char input[MAX_NAME_LENGTH + MAX_EMAIL_LENGTH + 2];

    while (1) {
        printf("Enter name and email (or type 'list' to view mailing list or 'quit' to exit): ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "list") == 0) {
            print_emails();
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            char* name = input;
            char* email = strchr(input, '<');

            if (email == NULL) {
                printf("Error: Invalid email format.\n");
            } else {
                *email = '\0';
                email++;
                add_email(name, email);
            }
        }
    }

    return 0;
}