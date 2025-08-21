//Falcon-180B DATASET v1.0 Category: Email Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define MAX_RECIPIENTS 10
#define MAX_RECIPIENT_LENGTH 256
#define MAX_BODY_LENGTH 4096

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_RECIPIENTS][MAX_RECIPIENT_LENGTH];
    int num_recipients;
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

void read_email_header(Email* email) {
    char line[MAX_EMAIL_LENGTH];
    while (fgets(line, MAX_EMAIL_LENGTH, stdin)!= NULL) {
        if (line[0] == 'F') {
            strcpy(email->from, &line[1]);
        } else if (line[0] == 'T') {
            int num_recipients = 0;
            char* recipients = &line[1];
            while (*recipients!= '\0') {
                if (num_recipients >= MAX_RECIPIENTS) {
                    break;
                }
                char* end = strchr(recipients, ',');
                if (end == NULL) {
                    end = &recipients[strlen(recipients)];
                }
                strncpy(email->to[num_recipients], recipients, end - recipients);
                email->to[num_recipients][end - recipients] = '\0';
                recipients = end + 1;
                num_recipients++;
            }
            email->num_recipients = num_recipients;
        } else if (line[0] == 'S') {
            strcpy(email->subject, &line[1]);
        }
    }
}

void read_email_body(Email* email) {
    char line[MAX_EMAIL_LENGTH];
    while (fgets(line, MAX_EMAIL_LENGTH, stdin)!= NULL) {
        strcat(email->body, line);
    }
    email->timestamp = time(NULL);
}

int main() {
    Email email;
    read_email_header(&email);
    read_email_body(&email);
    printf("From: %s\n", email.from);
    printf("To: ");
    for (int i = 0; i < email.num_recipients; i++) {
        printf("%s ", email.to[i]);
    }
    printf("\nSubject: %s\n", email.subject);
    printf("Body:\n%s", email.body);
    printf("Timestamp: %ld\n", email.timestamp);
    return 0;
}