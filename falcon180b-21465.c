//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_SUBJECT_LEN 256
#define MAX_FROM_LEN 256
#define MAX_TO_LEN 256
#define MAX_BODY_LEN 4096

#define SUBJECT_KEYWORD "Re:"
#define EMAIL_DELIMITER "\r\n\r\n"

typedef struct {
    char from[MAX_FROM_LEN];
    char to[MAX_TO_LEN];
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} Email;

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    Email email;

    fp = fopen("emails.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        if (strncmp(line, "From:", 6) == 0) {
            strcpy(email.from, line + 6);
        } else if (strncmp(line, "To:", 4) == 0) {
            strcpy(email.to, line + 4);
        } else if (strncmp(line, "Subject:", 9) == 0) {
            strcpy(email.subject, line + 9);
        } else if (strncmp(line, "Body:", 5) == 0) {
            strcpy(email.body, line + 5);
        } else if (strncmp(line, EMAIL_DELIMITER, strlen(EMAIL_DELIMITER)) == 0) {
            // End of email
            printf("From: %s\nTo: %s\nSubject: %s\n\n%s\n", email.from, email.to, email.subject, email.body);
            memset(&email, 0, sizeof(Email));
        }
    }

    fclose(fp);
    return 0;
}