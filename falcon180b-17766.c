//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Email;

void add_email(Email* emails, int count, char* name, char* email) {
    strcpy(emails[count].name, name);
    strcpy(emails[count].email, email);
}

void print_emails(Email* emails, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s <%s>\n", emails[i].name, emails[i].email);
    }
}

int main() {
    FILE* file = fopen("emails.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Email emails[MAX_EMAILS];
    int count = 0;

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* name = strtok(line, " ");
        char* email = strtok(NULL, "\n");

        if (name == NULL || email == NULL) {
            printf("Invalid line: %s\n", line);
            continue;
        }

        add_email(emails, count, name, email);
        count++;
    }

    fclose(file);

    print_emails(emails, count);

    return 0;
}