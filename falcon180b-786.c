//Falcon-180B DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_SUBJECT_LENGTH 1024

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_EMAIL_LENGTH];
} Email;

int main() {
    Email email;
    char input[MAX_EMAIL_LENGTH];
    int i = 0;
    int j = 0;
    int k = 0;
    int l = 0;
    int state = 0;

    printf("Enter the email:\n");
    fgets(input, MAX_EMAIL_LENGTH, stdin);

    while (input[i]!= '\n') {
        if (state == 0) {
            if (input[i] == ':') {
                state = 1;
            }
            else {
                email.from[j++] = tolower(input[i]);
            }
        }
        else if (state == 1) {
            if (input[i] == ':') {
                state = 2;
            }
            else {
                email.to[k++] = tolower(input[i]);
            }
        }
        else if (state == 2) {
            if (input[i] == ':') {
                state = 3;
            }
            else {
                email.subject[l++] = tolower(input[i]);
            }
        }
        else if (state == 3) {
            if (input[i] == '\n') {
                state = 4;
            }
            else {
                email.body[l++] = tolower(input[i]);
            }
        }
        else if (state == 4) {
            break;
        }
        i++;
    }

    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body: %s\n", email.body);

    return 0;
}