//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_HEADER_LENGTH 1024
#define MAX_SUBJECT_LENGTH 1024
#define MAX_BODY_LENGTH 1024
#define MAX_EMAIL_LENGTH 1024

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    char date[MAX_LINE_LENGTH];
} Email;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Email email;
    int found_headers = 0;
    int found_body = 0;
    int in_body = 0;

    file = fopen("email.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (found_headers == 0) {
            if (strstr(line, "From:")!= NULL) {
                strcpy(email.from, line);
                found_headers = 1;
            } else if (strstr(line, "To:")!= NULL) {
                strcpy(email.to, line);
                found_headers = 1;
            } else if (strstr(line, "Subject:")!= NULL) {
                strcpy(email.subject, line);
                found_headers = 1;
            } else if (strstr(line, "Date:")!= NULL) {
                strcpy(email.date, line);
                found_headers = 1;
            }
        } else if (found_body == 0) {
            if (strstr(line, "\r\n\r\n")!= NULL) {
                found_body = 1;
                in_body = 1;
            }
        } else if (in_body == 1) {
            strcat(email.body, line);
        }
    }

    fclose(file);

    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Date: %s\n", email.date);
    printf("Body:\n%s\n", email.body);

    return 0;
}