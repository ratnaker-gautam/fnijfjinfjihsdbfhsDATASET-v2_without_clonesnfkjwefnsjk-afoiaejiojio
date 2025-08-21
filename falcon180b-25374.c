//Falcon-180B DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 100
#define MAX_ATTACHMENTS 10
#define MAX_ATTACHMENT_SIZE 1000000 // 1 MB

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char email[MAX_SUBJECT_LENGTH];
} Recipient;

typedef struct {
    char filename[MAX_SUBJECT_LENGTH];
    char content[MAX_BODY_LENGTH];
    size_t size;
} Attachment;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    Recipient recipients[MAX_RECIPIENTS];
    Attachment attachments[MAX_ATTACHMENTS];
    int num_recipients;
    int num_attachments;
} Email;

void print_email(Email* email) {
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Recipients:\n");
    for (int i = 0; i < email->num_recipients; i++) {
        printf("%s <%s>\n", email->recipients[i].name, email->recipients[i].email);
    }
    printf("Attachments:\n");
    for (int i = 0; i < email->num_attachments; i++) {
        printf("%s (%zu bytes)\n", email->attachments[i].filename, email->attachments[i].size);
    }
}

int main() {
    // Example usage
    Email email = {
       .subject = "Test Email",
       .body = "Hello, world!",
       .recipients = {
            {"John Doe", "john@example.com"},
            {"Jane Doe", "jane@example.com"}
        },
       .num_recipients = 2,
       .attachments = {
            {"example.txt", "This is an example attachment.", 13},
            {"image.jpg", "This is an image attachment.", 100000}
        },
       .num_attachments = 2
    };

    print_email(&email);

    return 0;
}