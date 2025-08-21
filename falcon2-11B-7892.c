//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

typedef struct email {
    char from[100];
    char to[100];
    char subject[100];
    char body[1000];
} email_t;

void print_email(email_t email) {
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);
}

bool parse_email(email_t *email, char *line) {
    char *temp;
    char *field;

    temp = strtok(line, " \t");
    if (temp == NULL) {
        return false;
    }
    email->from[strlen(email->from)] = '\0';
    strcpy(email->from, temp);
    temp = strtok(NULL, " \t");
    if (temp == NULL) {
        return false;
    }
    email->to[strlen(email->to)] = '\0';
    strcpy(email->to, temp);
    temp = strtok(NULL, " \t");
    if (temp == NULL) {
        return false;
    }
    email->subject[strlen(email->subject)] = '\0';
    strcpy(email->subject, temp);
    temp = strtok(NULL, " \t");
    if (temp == NULL) {
        return false;
    }
    email->body[strlen(email->body)] = '\0';
    strcpy(email->body, temp);
    return true;
}

int main() {
    email_t email;
    char line[100];

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        if (parse_email(&email, line)) {
            print_email(email);
            memset(line, 0, sizeof(line));
        }
    }
    return 0;
}