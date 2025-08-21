//Falcon-180B DATASET v1.0 Category: Email Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_SUBJECT_SIZE 64

typedef struct email {
    char from[MAX_LINE_SIZE];
    char to[MAX_LINE_SIZE];
    char subject[MAX_SUBJECT_SIZE];
    char body[MAX_LINE_SIZE];
} Email;

int main() {
    Email email;
    char line[MAX_LINE_SIZE];
    char *token;
    int in_header = 1;
    int body_size = 0;

    printf("Enter your email:\n");
    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        if (in_header) {
            if (strncmp(line, "From:", 5) == 0) {
                strcpy(email.from, line + 6);
            } else if (strncmp(line, "To:", 3) == 0) {
                strcpy(email.to, line + 4);
            } else if (strncmp(line, "Subject:", 8) == 0) {
                strcpy(email.subject, line + 9);
                in_header = 0;
            }
        } else {
            body_size += strlen(line);
            if (body_size >= MAX_LINE_SIZE) {
                printf("Error: Body is too large\n");
                exit(1);
            }
            strcat(email.body, line);
        }
    }

    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);

    return 0;
}