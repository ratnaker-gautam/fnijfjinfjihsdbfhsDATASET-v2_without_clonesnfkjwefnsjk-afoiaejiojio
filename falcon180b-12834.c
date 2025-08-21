//Falcon-180B DATASET v1.0 Category: Email Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define MAX_RECIPIENT_LENGTH 256
#define MAX_BODY_LENGTH 10240

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_RECIPIENT_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

int main() {
    Email email;
    char input[MAX_EMAIL_LENGTH];
    char *token;
    int state = 0;
    int i = 0;

    printf("Enter email:\n");
    fgets(input, MAX_EMAIL_LENGTH, stdin);

    token = strtok(input, "\r\n");
    while (token!= NULL) {
        if (state == 0) {
            strcpy(email.from, token);
            state++;
        } else if (state == 1) {
            strcpy(email.to, token);
            state++;
        } else if (state == 2) {
            strcpy(email.subject, token);
            state++;
        } else if (state == 3) {
            strcpy(email.body, token);
            state = 0;
        }
        token = strtok(NULL, "\r\n");
    }

    email.timestamp = time(NULL);

    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s", email.body);

    return 0;
}