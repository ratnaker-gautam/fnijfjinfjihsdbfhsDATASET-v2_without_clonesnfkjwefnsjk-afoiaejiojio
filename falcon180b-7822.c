//Falcon-180B DATASET v1.0 Category: Email Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *subject;
    char *body;
} email;

int main() {
    char input[1000];
    email *inbox[100];
    int inbox_count = 0;
    int i;

    srand(time(NULL));

    while (1) {
        printf("Enter your command:\n");
        fgets(input, 1000, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        } else if (strcmp(input, "send") == 0) {
            printf("Enter recipient email address:\n");
            fgets(input, 1000, stdin);

            printf("Enter subject:\n");
            fgets(input, 1000, stdin);

            char *subject = strtok(input, "\n");
            char *body = input;

            email *new_email = (email*) malloc(sizeof(email));
            new_email->subject = subject;
            new_email->body = body;

            for (i = 0; i < inbox_count; i++) {
                if (strcmp(inbox[i]->subject, subject) == 0) {
                    printf("Duplicate subject detected. Email not sent.\n");
                    free(new_email->subject);
                    free(new_email->body);
                    free(new_email);
                    break;
                }
            }

            if (i == inbox_count) {
                inbox[inbox_count] = new_email;
                inbox_count++;
            }
        } else if (strcmp(input, "inbox") == 0) {
            for (i = 0; i < inbox_count; i++) {
                printf("Subject: %s\n", inbox[i]->subject);
                printf("Body:\n%s\n", inbox[i]->body);
            }
        } else if (strcmp(input, "delete") == 0) {
            printf("Enter email subject to delete:\n");
            fgets(input, 1000, stdin);

            char *subject = strtok(input, "\n");

            for (i = 0; i < inbox_count; i++) {
                if (strcmp(inbox[i]->subject, subject) == 0) {
                    free(inbox[i]->subject);
                    free(inbox[i]->body);
                    free(inbox[i]);

                    for (int j = i; j < inbox_count - 1; j++) {
                        inbox[j] = inbox[j + 1];
                    }

                    inbox_count--;
                    break;
                }
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}