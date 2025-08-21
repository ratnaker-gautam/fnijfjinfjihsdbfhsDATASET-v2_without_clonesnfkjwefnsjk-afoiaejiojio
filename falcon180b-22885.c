//Falcon-180B DATASET v1.0 Category: Email Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_SUBJECT 100
#define MAX_FROM 100
#define MAX_TO 100
#define MAX_BODY 1000

typedef struct {
    char subject[MAX_SUBJECT];
    char from[MAX_FROM];
    char to[MAX_TO];
    char body[MAX_BODY];
} Email;

Email parse_email(char *line) {
    Email email;
    char *token;
    int i = 0;

    token = strtok(line, ":");
    while (token!= NULL) {
        if (i == 0) {
            strcpy(email.subject, token);
        } else if (i == 1) {
            strcpy(email.from, token);
        } else if (i == 2) {
            strcpy(email.to, token);
        } else if (i == 3) {
            strcpy(email.body, token);
        }
        i++;
        token = strtok(NULL, ":");
    }

    return email;
}

void send_email(Email email) {
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);
}

int main() {
    FILE *fp;
    char line[MAX_LINE];
    Email email;

    fp = fopen("emails.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE, fp)!= NULL) {
        email = parse_email(line);
        send_email(email);
    }

    fclose(fp);
    return 0;
}