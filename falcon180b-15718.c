//Falcon-180B DATASET v1.0 Category: Email Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORD 1024

int main() {
    char line[MAX_LINE];
    char word[MAX_WORD];
    char email[MAX_LINE];
    int in_email = 0;
    int in_name = 0;
    int in_subject = 0;
    int in_body = 0;

    printf("Enter your name:\n");
    fgets(line, MAX_LINE, stdin);
    strcpy(email, line);
    in_name = 1;

    while (fgets(line, MAX_LINE, stdin)!= NULL) {
        if (in_name && strstr(line, "From:")!= NULL) {
            strcpy(email, line);
            in_email = 1;
            in_name = 0;
        }
        else if (in_email && strstr(line, "Subject:")!= NULL) {
            in_subject = 1;
        }
        else if (in_email && strstr(line, "To:")!= NULL) {
            in_body = 1;
        }
        else if (in_body && strstr(line, "\r\n\r\n")!= NULL) {
            printf("Email received from %s:\n", email);
            printf("Subject: ");
            while (fgets(line, MAX_LINE, stdin)!= NULL && strcmp(line, "\r\n")!= 0) {
                printf("%s", line);
            }
            printf("\n");
            printf("Body:\n");
            while (fgets(line, MAX_LINE, stdin)!= NULL && strcmp(line, "\r\n")!= 0) {
                printf("%s", line);
            }
            printf("\n");
            in_body = 0;
        }
        else if (in_body) {
            printf("%s", line);
        }
    }

    return 0;
}