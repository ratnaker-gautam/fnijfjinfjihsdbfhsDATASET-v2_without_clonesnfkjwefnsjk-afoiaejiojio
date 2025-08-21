//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define DELIMITER ','

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Email;

void add_email(Email *list, int count, char *name, char *email) {
    if (count >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }
    strcpy(list[count].name, name);
    strcpy(list[count].email, email);
    count++;
}

void print_emails(Email *list, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s <%s>\n", list[i].name, list[i].email);
    }
}

int main() {
    Email list[MAX_EMAILS];
    int count = 0;
    char line[MAX_EMAIL_LEN];
    char *name, *email;

    printf("Enter emails in the format 'Name <email>':\n");
    while (fgets(line, MAX_EMAIL_LEN, stdin)!= NULL) {
        name = strtok(line, DELIMITER);
        email = strtok(NULL, DELIMITER);
        if (name == NULL || email == NULL) {
            printf("Invalid email format.\n");
            continue;
        }
        add_email(list, count, name, email);
    }

    printf("Emails:\n");
    print_emails(list, count);

    return 0;
}