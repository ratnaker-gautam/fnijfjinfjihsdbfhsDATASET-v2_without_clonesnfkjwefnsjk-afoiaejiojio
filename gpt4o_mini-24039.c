//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define SPAM_KEYWORDS 5

const char *spam_keywords[SPAM_KEYWORDS] = {
    "win", 
    "free", 
    "winner", 
    "click here", 
    "urgent"
};

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool is_spam(const Email *email) {
    char temp_subject[MAX_SUBJECT_LENGTH];
    char temp_body[MAX_BODY_LENGTH];

    // Copy the subject and body for processing
    strcpy(temp_subject, email->subject);
    strcpy(temp_body, email->body);
    
    to_lowercase(temp_subject);
    to_lowercase(temp_body);

    // Check for spam keywords in the subject and body
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(temp_subject, spam_keywords[i]) != NULL ||
            strstr(temp_body, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void print_email(const Email *email, bool isSpam) {
    printf("Subject: %s\n", email->subject);
    printf("Body: %s\n", email->body);
    if (isSpam) {
        printf("Status: SPAM\n\n");
    } else {
        printf("Status: NOT SPAM\n\n");
    }
}

int main() {
    Email emails[MAX_EMAILS];
    int email_count = 0;

    printf("Welcome to the Email Spam Detection System!\n");

    while (email_count < MAX_EMAILS) {
        printf("Enter email subject (or type 'exit' to finish): ");
        fgets(emails[email_count].subject, MAX_SUBJECT_LENGTH, stdin);
        
        if (strncmp(emails[email_count].subject, "exit", 4) == 0) {
            break;
        }

        printf("Enter email body: ");
        fgets(emails[email_count].body, MAX_BODY_LENGTH, stdin);
        
        bool spam_status = is_spam(&emails[email_count]);
        print_email(&emails[email_count], spam_status);
        
        email_count++;
    }

    printf("You entered a total of %d emails.\n", email_count);
    printf("Exiting the Email Spam Detection System. Goodbye!\n");
    
    return 0;
}