//Falcon-180B DATASET v1.0 Category: Email Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_SIZE 1024
#define MAX_SUBJECT_SIZE 64
#define MAX_EMAILS 100
#define MAX_RECIPIENTS 50
#define MAX_ATTACHMENTS 10

typedef struct {
    char name[MAX_LINE_SIZE];
    char email[MAX_LINE_SIZE];
} Contact;

typedef struct {
    char subject[MAX_SUBJECT_SIZE];
    char body[MAX_LINE_SIZE];
    time_t timestamp;
    int num_attachments;
    char attachments[MAX_ATTACHMENTS][MAX_LINE_SIZE];
    char sender[MAX_LINE_SIZE];
} Email;

typedef struct {
    Email emails[MAX_EMAILS];
    int num_emails;
    Contact contacts[MAX_RECIPIENTS];
    int num_contacts;
} Inbox;

Inbox inbox;

void init_inbox() {
    inbox.num_emails = 0;
    inbox.num_contacts = 0;
}

void add_contact(char* name, char* email) {
    if (inbox.num_contacts == MAX_RECIPIENTS) {
        printf("Error: Too many contacts.\n");
        return;
    }

    strcpy(inbox.contacts[inbox.num_contacts++].name, name);
    strcpy(inbox.contacts[inbox.num_contacts - 1].email, email);
}

void add_email(char* subject, char* body, time_t timestamp, int num_attachments, char* attachments[], char* sender) {
    if (inbox.num_emails == MAX_EMAILS) {
        printf("Error: Inbox full.\n");
        return;
    }

    strcpy(inbox.emails[inbox.num_emails].subject, subject);
    strcpy(inbox.emails[inbox.num_emails].body, body);
    inbox.emails[inbox.num_emails].timestamp = timestamp;
    inbox.emails[inbox.num_emails].num_attachments = num_attachments;

    for (int i = 0; i < num_attachments; i++) {
        strcpy(inbox.emails[inbox.num_emails].attachments[i], attachments[i]);
    }

    strcpy(inbox.emails[inbox.num_emails++].sender, sender);
}

void print_email(int index) {
    printf("Subject: %s\n", inbox.emails[index].subject);
    printf("From: %s\n", inbox.emails[index].sender);
    printf("Body:\n%s\n", inbox.emails[index].body);

    for (int i = 0; i < inbox.emails[index].num_attachments; i++) {
        printf("Attachment %d:\n%s\n", i+1, inbox.emails[index].attachments[i]);
    }
}

void search_emails(char* keyword) {
    for (int i = 0; i < inbox.num_emails; i++) {
        if (strstr(inbox.emails[i].subject, keyword) || strstr(inbox.emails[i].body, keyword)) {
            print_email(i);
        }
    }
}

int main() {
    init_inbox();

    add_contact("John Doe", "john@example.com");
    add_contact("Jane Doe", "jane@example.com");

    add_email("Test Email", "Hello, world!", time(NULL), 0, NULL, "sender@example.com");

    search_emails("world");

    return 0;
}