//Falcon-180B DATASET v1.0 Category: Email Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define MAX_SUBJECT 1024
#define MAX_BODY 10240

typedef struct {
    char from[MAX_LINE];
    char to[MAX_LINE];
    char subject[MAX_SUBJECT];
    time_t timestamp;
    char body[MAX_BODY];
} Email;

Email emails[100];
int num_emails = 0;

void add_email(Email *email) {
    if (num_emails >= 100) {
        printf("Error: Email inbox is full!\n");
        return;
    }
    memcpy(&emails[num_emails], email, sizeof(Email));
    num_emails++;
}

void print_emails() {
    for (int i = 0; i < num_emails; i++) {
        Email *email = &emails[i];
        printf("%d. %s -> %s (%s)\n", i + 1, email->from, email->to, email->subject);
    }
}

void read_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index!\n");
        return;
    }
    Email *email = &emails[index];
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
}

void delete_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index!\n");
        return;
    }
    memmove(&emails[index], &emails[index + 1], sizeof(Email) * (num_emails - index - 1));
    num_emails--;
}

int main() {
    char from[MAX_LINE] = "sender@example.com";
    char to[MAX_LINE] = "recipient@example.com";
    char subject[MAX_SUBJECT] = "Test Email";
    char body[MAX_BODY] = "Hello, world!\n";
    Email email = {
       .from = from,
       .to = to,
       .subject = subject,
       .timestamp = time(NULL),
       .body = body
    };
    add_email(&email);
    print_emails();
    read_email(0);
    delete_email(0);
    return 0;
}