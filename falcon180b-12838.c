//Falcon-180B DATASET v1.0 Category: Email Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_EMAIL_LEN 100

struct email {
    char from[MAX_EMAIL_LEN];
    char to[MAX_EMAIL_LEN];
    char subject[MAX_LINE_LEN];
    char body[MAX_LINE_LEN];
};

void read_email(struct email *email) {
    char line[MAX_LINE_LEN];
    memset(email, 0, sizeof(struct email));
    printf("Enter the email details:\n");
    printf("From: ");
    fgets(line, MAX_LINE_LEN, stdin);
    strncpy(email->from, line, MAX_EMAIL_LEN);
    email->from[MAX_EMAIL_LEN-1] = '\0';
    printf("To: ");
    fgets(line, MAX_LINE_LEN, stdin);
    strncpy(email->to, line, MAX_EMAIL_LEN);
    email->to[MAX_EMAIL_LEN-1] = '\0';
    printf("Subject: ");
    fgets(line, MAX_LINE_LEN, stdin);
    strncpy(email->subject, line, MAX_LINE_LEN);
    email->subject[MAX_LINE_LEN-1] = '\0';
    printf("Body: ");
    fgets(line, MAX_LINE_LEN, stdin);
    strncpy(email->body, line, MAX_LINE_LEN);
    email->body[MAX_LINE_LEN-1] = '\0';
}

void send_email(struct email email) {
    printf("Sending email...\n");
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body: %s\n", email.body);
}

int main() {
    struct email email;
    read_email(&email);
    send_email(email);
    return 0;
}