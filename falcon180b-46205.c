//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 1000000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char from[MAX_LINE_LENGTH];
    char to[MAX_LINE_LENGTH];
    char date[MAX_LINE_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

int main() {
    FILE *file;
    Email email;
    char line[MAX_LINE_LENGTH];
    int subject_len = 0;
    int body_len = 0;
    int in_body = 0;

    file = fopen("inbox", "r");
    if (file == NULL) {
        printf("Error: could not open inbox.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncasecmp(line, "Subject:", 8) == 0) {
            strcpy(email.subject, line + 9);
            subject_len = strlen(email.subject);
        } else if (strncasecmp(line, "From:", 5) == 0) {
            strcpy(email.from, line + 6);
        } else if (strncasecmp(line, "To:", 3) == 0) {
            strcpy(email.to, line + 4);
        } else if (strncasecmp(line, "Date:", 5) == 0) {
            strcpy(email.date, line + 6);
        } else if (in_body) {
            strncat(email.body, line, MAX_BODY_LENGTH - body_len - 2);
            body_len += strlen(line) - 2;
        } else if (strncasecmp(line, "Content-Type:", 13) == 0) {
            if (strstr(line, "text/plain")!= NULL) {
                in_body = 1;
            }
        }
    }

    if (subject_len == 0 || body_len == 0) {
        printf("Error: invalid email format.\n");
        exit(1);
    }

    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Date: %s\n", email.date);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);

    return 0;
}