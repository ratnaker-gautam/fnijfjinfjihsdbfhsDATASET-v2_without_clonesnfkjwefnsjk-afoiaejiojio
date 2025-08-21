//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 256

struct Email {
    char sender[MAX_EMAIL_LENGTH];
    char recipient[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
};

struct Email emails[MAX_EMAILS];
int email_count = 0;

void add_email(char *sender, char *recipient, char *subject, char *body) {
    if (email_count >= MAX_EMAILS) {
        printf("Email limit reached. Cannot add more emails.\n");
        return;
    }
    strcpy(emails[email_count].sender, sender);
    strcpy(emails[email_count].recipient, recipient);
    strcpy(emails[email_count].subject, subject);
    strcpy(emails[email_count].body, body);
    email_count++;
}

void print_emails() {
    for (int i = 0; i < email_count; i++) {
        printf("Email %d: From: %s, To: %s, Subject: %s, Body: %s\n", i, emails[i].sender, emails[i].recipient, emails[i].subject, emails[i].body);
    }
}

void delete_email(int index) {
    if (index >= email_count) {
        printf("Invalid email index. Cannot delete email.\n");
        return;
    }
    for (int i = index; i < email_count - 1; i++) {
        emails[i] = emails[i + 1];
    }
    email_count--;
}

void spam_detection(char *body) {
    char *keywords[] = {"viagra", "pills", "phentermine", "herbal", "weight loss", "penis enlargement", "diet", "pills"};
    int keyword_count = sizeof(keywords) / sizeof(char*);
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(body, keywords[i]) != NULL) {
            printf("Spam detected. Email has been deleted.\n");
            delete_email(i);
            break;
        }
    }
}

int main() {
    add_email("spammer@gmail.com", "victim@gmail.com", "Urgent: Free Money", "You have won $1000 in a free money giveaway! Click on the link to claim your prize: <https://www.google.com/rewards>");
    add_email("spammer@gmail.com", "victim@gmail.com", "Important: Urgent", "Your account has been compromised. Click on the link to reset your password: <https://www.google.com/reset>");
    add_email("victim@gmail.com", "spammer@gmail.com", "Re: Important: Urgent", "I have reset my password and I am still receiving these emails. Please stop sending me these emails.");
    spam_detection(emails[2].body);
    print_emails();
    return 0;
}