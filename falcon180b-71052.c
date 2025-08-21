//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1024

typedef struct {
    char from[MAX_SUBJECT_LENGTH];
    char to[MAX_SUBJECT_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

int main() {
    Email email;
    char input[MAX_BODY_LENGTH];
    char *token;
    int i = 0;

    printf("Enter the email details:\n");
    printf("From: ");
    fgets(input, MAX_BODY_LENGTH, stdin);
    strcpy(email.from, input);

    printf("To: ");
    fgets(input, MAX_BODY_LENGTH, stdin);
    strcpy(email.to, input);

    printf("Subject: ");
    fgets(input, MAX_BODY_LENGTH, stdin);
    strcpy(email.subject, input);

    printf("Body: ");
    fgets(email.body, MAX_BODY_LENGTH, stdin);

    token = strtok(email.body, " ");
    while (token!= NULL) {
        i++;
        if (i > MAX_BODY_LENGTH - 1) {
            printf("Error: Body is too long.\n");
            return 1;
        }
        strcpy(input, token);
        if (isalpha(input[0])) {
            printf("Error: Body must start with a letter.\n");
            return 1;
        }
        strcat(email.body, input);
        strcat(email.body, " ");
        token = strtok(NULL, " ");
    }

    printf("Email:\n");
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body: %s\n", email.body);

    return 0;
}