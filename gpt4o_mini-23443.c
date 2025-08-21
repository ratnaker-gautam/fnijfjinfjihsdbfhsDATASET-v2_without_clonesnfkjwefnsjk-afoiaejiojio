//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_EMAILS 100
#define MAX_LENGTH 256

// Function to define spam keywords
const char* spam_keywords[] = {
    "free", "winner", "click here", "buy now", "subscribe", "limited time offer", 
    "act now", "money back", "guarantee", "discount", "urgent", "risk free", 
    "instant", "cash", "credit", NULL // NULL terminator for the keyword list
};

// Function to detect spam in a given email
bool is_spam(const char* email) {
    for (const char** keyword = spam_keywords; *keyword != NULL; keyword++) {
        if (strstr(email, *keyword) != NULL) {
            return true; // If we find a keyword, return true
        }
    }
    return false; // No keywords found, hence not spam
}

// Function to read emails from a file
int read_emails(const char* filename, char emails[MAX_EMAILS][MAX_LENGTH]) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open the file");
        return -1;
    }

    int count = 0;
    while (fgets(emails[count], MAX_LENGTH, file) && count < MAX_EMAILS) {
        // Remove newline character, if present
        emails[count][strcspn(emails[count], "\n")] = 0;
        count++;
    }
    
    fclose(file);
    return count; // Return the total number of emails read
}

// Function to write spam emails to a file
void write_spam_emails(const char* filename, char spam_emails[MAX_EMAILS][MAX_LENGTH], int count) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open the file");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", spam_emails[i]);
    }

    fclose(file);
}

// Main function to run the spam detection system
int main() {
    char emails[MAX_EMAILS][MAX_LENGTH];
    char spam_emails[MAX_EMAILS][MAX_LENGTH];
    int total_emails, spam_count = 0;

    printf("Welcome to the Email Spam Detection System!\n");
    printf("Reading emails from 'emails.txt'...\n");
    
    total_emails = read_emails("emails.txt", emails);
    if (total_emails < 0) {
        return EXIT_FAILURE; // If reading failed, exit
    }

    printf("Total emails read: %d\n", total_emails);

    // Check each email for spam
    for (int i = 0; i < total_emails; i++) {
        if (is_spam(emails[i])) {
            printf("Spam detected: %s\n", emails[i]);
            strcpy(spam_emails[spam_count++], emails[i]); // Save the spam email
        }
    }
    
    printf("Total spam emails detected: %d\n", spam_count);
    
    // Write the spam emails to a file
    if (spam_count > 0) {
        write_spam_emails("spam_emails.txt", spam_emails, spam_count);
        printf("Spam emails written to 'spam_emails.txt'.\n");
    } else {
        printf("No spam emails found.\n");
    }

    printf("Spam Detection Process Completed!\n");
    return EXIT_SUCCESS;
}