//Falcon-180B DATASET v1.0 Category: Email Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAX_EMAILS 100
#define SUBJECT_LEN 100
#define BODY_LEN 1000
#define FROM_LEN 100
#define TO_LEN 100
#define CC_LEN 100
#define TIMESTAMP_LEN 20

typedef struct {
    char subject[SUBJECT_LEN];
    char body[BODY_LEN];
    char from[FROM_LEN];
    char to[TO_LEN];
    char cc[CC_LEN];
    char timestamp[TIMESTAMP_LEN];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(const char* subject, const char* body, const char* from, const char* to, const char* cc) {
    strncpy(emails[num_emails].subject, subject, SUBJECT_LEN);
    strncpy(emails[num_emails].body, body, BODY_LEN);
    strncpy(emails[num_emails].from, from, FROM_LEN);
    strncpy(emails[num_emails].to, to, TO_LEN);
    strncpy(emails[num_emails].cc, cc, CC_LEN);
    time_t now = time(NULL);
    strftime(emails[num_emails].timestamp, TIMESTAMP_LEN, "%Y-%m-%d %H:%M:%S", localtime(&now));
    num_emails++;
}

void print_email(int index) {
    if (index >= 0 && index < num_emails) {
        printf("Subject: %s\n", emails[index].subject);
        printf("Body: %s\n", emails[index].body);
        printf("From: %s\n", emails[index].from);
        printf("To: %s\n", emails[index].to);
        printf("CC: %s\n", emails[index].cc);
        printf("Timestamp: %s\n\n", emails[index].timestamp);
    } else {
        printf("Invalid email index.\n");
    }
}

void print_all_emails() {
    for (int i = 0; i < num_emails; i++) {
        print_email(i);
    }
}

int main() {
    add_email("Hello World", "This is a test email.", "sender@example.com", "recipient@example.com", "");
    add_email("Meeting Reminder", "Don't forget about our meeting tomorrow at 10am.", "boss@example.com", "team@example.com", "");
    print_all_emails();
    return 0;
}