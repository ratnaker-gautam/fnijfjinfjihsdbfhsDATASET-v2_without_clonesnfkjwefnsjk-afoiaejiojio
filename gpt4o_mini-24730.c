//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_SIZE 256
#define MAX_BODY_SIZE 1024

// Structure for emails
typedef struct {
    char subject[MAX_SUBJECT_SIZE];
    char body[MAX_BODY_SIZE];
} Email;

// Function prototypes
void initializeEmails(Email emails[], int count);
void addEmail(Email emails[], int *count, const char *subject, const char *body);
bool isSpam(const char *body);
void displayEmails(const Email emails[], int count);
void filterSpam(const Email emails[], int count);

int main() {
    Email emails[MAX_EMAILS];
    int emailCount = 0;

    // Initializing email data
    initializeEmails(emails, emailCount);

    // Sample emails
    addEmail(emails, &emailCount, "Congratulations!", "You've won a million dollars! Click here to claim.");
    addEmail(emails, &emailCount, "Meeting Reminder", "Don't forget about our meeting tomorrow at 10 AM.");
    addEmail(emails, &emailCount, "Urgent: Account Update", "Please verify your account information, or it will be suspended!");
    addEmail(emails, &emailCount, "Friendly Reminder", "Just a friendly reminder for our dinner tonight.");
    
    // Display all emails
    printf("All Emails:\n");
    displayEmails(emails, emailCount);

    // Filter spam emails
    printf("\nFiltered Spam Emails:\n");
    filterSpam(emails, emailCount);
    
    return 0;
}

// Function to initialize emails
void initializeEmails(Email emails[], int count) {
    for (int i = 0; i < count; i++) {
        strcpy(emails[i].subject, "");
        strcpy(emails[i].body, "");
    }
}

// Function to add an email
void addEmail(Email emails[], int *count, const char *subject, const char *body) {
    if (*count < MAX_EMAILS) {
        strcpy(emails[*count].subject, subject);
        strcpy(emails[*count].body, body);
        (*count)++;
    } else {
        printf("Email storage full! Cannot add more emails.\n");
    }
}

// Spam detection logic
bool isSpam(const char *body) {
    const char *spamKeywords[] = { "won", "click here", "urgent", "suspended", NULL };
    
    for (int i = 0; spamKeywords[i] != NULL; i++) {
        if (strstr(body, spamKeywords[i]) != NULL) {
            return true; // It's a spam email
        }
    }
    
    return false; // Not a spam
}

// Function to display all emails
void displayEmails(const Email emails[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Subject: %s\n", emails[i].subject);
        printf("Body: %s\n\n", emails[i].body);
    }
}

// Function to filter out spam emails
void filterSpam(const Email emails[], int count) {
    for (int i = 0; i < count; i++) {
        if (isSpam(emails[i].body)) {
            printf("Subject: %s\n", emails[i].subject);
            printf("Body: %s\n\n", emails[i].body);
        }
    }
}