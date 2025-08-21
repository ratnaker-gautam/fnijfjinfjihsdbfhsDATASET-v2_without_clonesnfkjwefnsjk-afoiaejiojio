//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_SUBJECT_LEN 256
#define MAX_EMAIL_LEN 1024

typedef struct {
    char *email;
    char *subject;
    char *body;
} Email;

void read_email(FILE *fp, Email *email) {
    char line[MAX_LINE_LEN];
    char *token;

    fgets(line, MAX_LINE_LEN, fp);
    email->email = strdup(line);

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        if (strncasecmp(line, "Subject:", 8) == 0) {
            token = strtok(line + 8, ":");
            email->subject = strdup(token);
        } else if (strncasecmp(line, "Content-Type:", 13) == 0) {
            token = strtok(line + 13, ":");
            if (strcasecmp(token, "text/plain") == 0) {
                email->body = strdup(line + strlen("Content-Type: text/plain"));
            }
        }
    }
}

void print_email(Email *email) {
    printf("From: %s\n", email->email);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s", email->body);
}

int main() {
    FILE *fp;
    Email email;

    fp = fopen("inbox.mbox", "r");
    if (fp == NULL) {
        printf("Error opening inbox\n");
        return 1;
    }

    while (fread(&email, sizeof(Email), 1, fp) == 1) {
        read_email(fp, &email);
        print_email(&email);
    }

    fclose(fp);
    return 0;
}