//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define MAX_SUBJECT 1024
#define MAX_FROM 1024
#define MAX_TO 1024
#define MAX_BODY 1024

typedef struct {
    char *subject;
    char *from;
    char *to;
    char *body;
} email_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE];
    char subject[MAX_SUBJECT];
    char from[MAX_FROM];
    char to[MAX_TO];
    char body[MAX_BODY];
    email_t email;

    if (argc!= 2) {
        printf("Usage: %s <email_file>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE, fp)!= NULL) {
        if (strncmp(line, "Subject:", 8) == 0) {
            strcpy(subject, &line[9]);
        } else if (strncmp(line, "From:", 6) == 0) {
            strcpy(from, &line[7]);
        } else if (strncmp(line, "To:", 4) == 0) {
            strcpy(to, &line[5]);
        } else if (strncmp(line, "Content-Type:", 14) == 0) {
            char *content_type = &line[15];
            if (strncmp(content_type, "text/plain", 10) == 0) {
                strcpy(body, "");
                while (fgets(line, MAX_LINE, fp)!= NULL) {
                    if (strncmp(line, "\r\n\r\n", 6) == 0) {
                        break;
                    } else {
                        strcat(body, line);
                    }
                }
            }
        }
    }

    email.subject = strdup(subject);
    email.from = strdup(from);
    email.to = strdup(to);
    email.body = strdup(body);

    printf("Subject: %s\n", email.subject);
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Body:\n%s\n", email.body);

    fclose(fp);
    return 0;
}