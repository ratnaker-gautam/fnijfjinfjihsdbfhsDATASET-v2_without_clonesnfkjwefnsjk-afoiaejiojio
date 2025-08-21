//Falcon-180B DATASET v1.0 Category: Email Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char from[MAX_EMAILS][100];
    char subject[MAX_EMAILS][MAX_SUBJECT_LENGTH];
    char body[MAX_EMAILS][MAX_BODY_LENGTH];
    time_t timestamp[MAX_EMAILS];
    int num_emails;
} EmailBox;

void EmailBox_init(EmailBox* box) {
    box->num_emails = 0;
}

int EmailBox_add_email(EmailBox* box, const char* from, const char* subject, const char* body) {
    if (box->num_emails >= MAX_EMAILS) {
        return -1;
    }

    strcpy(box->from[box->num_emails], from);
    strcpy(box->subject[box->num_emails], subject);
    strcpy(box->body[box->num_emails], body);
    box->timestamp[box->num_emails] = time(NULL);
    box->num_emails++;

    return 0;
}

int main() {
    EmailBox box;
    EmailBox_init(&box);

    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char* command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            char* from = strtok(NULL, " ");
            char* subject = strtok(NULL, " ");
            char* body = strtok(NULL, "\n");

            if (from == NULL || subject == NULL || body == NULL) {
                printf("Invalid email format.\n");
                continue;
            }

            int ret = EmailBox_add_email(&box, from, subject, body);
            if (ret == 0) {
                printf("Email added successfully.\n");
            } else {
                printf("Email box is full.\n");
            }
        } else if (strcmp(command, "list") == 0) {
            for (int i = 0; i < box.num_emails; i++) {
                printf("From: %s\nSubject: %s\nBody:\n%s\n\n", box.from[i], box.subject[i], box.body[i]);
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}