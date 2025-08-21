//Falcon-180B DATASET v1.0 Category: Email Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10
#define MAX_ATTACHMENTS 5

typedef struct {
    char name[50];
    char email[100];
} recipient;

typedef struct {
    char filename[100];
    char content[1000];
} attachment;

typedef struct {
    char from[100];
    char to[MAX_RECIPIENTS][100];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_attachments;
    attachment attachments[MAX_ATTACHMENTS];
} email;

void send_email(email* e) {
    printf("Sending email from %s to %s with subject %s...\n", e->from, e->to[0], e->subject);
    printf("Body:\n%s\n", e->body);
    for (int i = 0; i < e->num_attachments; i++) {
        printf("Attachment %d: %s\n", i+1, e->attachments[i].filename);
        printf("%s\n", e->attachments[i].content);
    }
}

int main() {
    email e;
    strcpy(e.from, "sender@example.com");
    strcpy(e.to[0], "recipient1@example.com");
    e.num_attachments = 2;
    strcpy(e.attachments[0].filename, "attachment1.txt");
    strcpy(e.attachments[0].content, "This is the content of attachment 1. ");
    strcpy(e.attachments[1].filename, "attachment2.jpg");
    strcpy(e.attachments[1].content, "This is the content of attachment 2 in binary format. ");
    strcpy(e.subject, "Test Email");
    strcpy(e.body, "Hello,\n\nThis is a test email sent from a C program. It has two attachments: a text file and an image file. ");
    send_email(&e);
    return 0;
}