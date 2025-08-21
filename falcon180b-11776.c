//Falcon-180B DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LEN 1000
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 10000

typedef struct {
    char *from;
    char *to;
    char *subject;
    char *body;
} Email;

Email *parse_email(char *raw_email);
void print_email(Email *email);
void free_email(Email *email);

int main() {
    char raw_email[MAX_EMAIL_LEN];
    Email *email = NULL;

    printf("Enter a raw email: ");
    fgets(raw_email, MAX_EMAIL_LEN, stdin);

    email = parse_email(raw_email);
    if (email) {
        printf("From: %s\n", email->from);
        printf("To: %s\n", email->to);
        printf("Subject: %s\n", email->subject);
        printf("Body:\n%s\n", email->body);
        free_email(email);
    }

    return 0;
}

Email *parse_email(char *raw_email) {
    Email *email = malloc(sizeof(Email));
    if (!email) {
        printf("Error: Out of memory\n");
        return NULL;
    }

    memset(email, 0, sizeof(Email));

    char *email_header = raw_email;
    char *email_body = strstr(raw_email, "\r\n\r\n");
    if (!email_body) {
        printf("Error: Invalid email format\n");
        free(email);
        return NULL;
    }

    *email_body = '\0';
    email_body += 4; // skip "\r\n\r\n"

    email->from = strtok(email_header, "\r\n");
    email->to = strtok(NULL, "\r\n");
    email->subject = strtok(NULL, "\r\n");

    if (!email->from ||!email->to ||!email->subject) {
        printf("Error: Invalid email format\n");
        free(email);
        return NULL;
    }

    email->body = strdup(email_body);

    return email;
}

void print_email(Email *email) {
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
}

void free_email(Email *email) {
    if (!email) {
        return;
    }

    free(email->from);
    free(email->to);
    free(email->subject);
    free(email->body);
    free(email);
}