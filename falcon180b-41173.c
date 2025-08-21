//Falcon-180B DATASET v1.0 Category: Email Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 1024

typedef struct {
    char subject[MAX_EMAIL_LENGTH];
    char sender[MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
} Email;

int main() {
    char input[MAX_EMAIL_LENGTH];
    Email email;
    int email_count = 0;
    FILE *email_file = fopen("emails.txt", "w");

    if (email_file == NULL) {
        printf("Error: could not open email file.\n");
        return 1;
    }

    while (1) {
        printf("Enter email subject: ");
        fgets(input, MAX_EMAIL_LENGTH, stdin);
        strcpy(email.subject, input);
        input[strcspn(input, "\r\n")] = '\0';

        printf("Enter email sender: ");
        fgets(input, MAX_EMAIL_LENGTH, stdin);
        strcpy(email.sender, input);
        input[strcspn(input, "\r\n")] = '\0';

        printf("Enter email body: ");
        fgets(input, MAX_EMAIL_LENGTH, stdin);
        strcpy(email.body, input);
        input[strcspn(input, "\r\n")] = '\0';

        if (strlen(email.subject) == 0 || strlen(email.sender) == 0 || strlen(email.body) == 0) {
            printf("Invalid email. Try again.\n");
            continue;
        }

        fprintf(email_file, "Subject: %s\nSender: %s\nBody: %s\n\n", email.subject, email.sender, email.body);
        email_count++;

        printf("Email %d saved to file.\n", email_count);
    }

    fclose(email_file);
    return 0;
}