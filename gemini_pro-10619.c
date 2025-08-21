//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 1024

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} email_t;

int main() {
    // Read the email from standard input
    email_t email;
    printf("Enter the subject of the email: ");
    fgets(email.subject, MAX_SUBJECT_LENGTH, stdin);
    printf("Enter the body of the email: ");
    fgets(email.body, MAX_BODY_LENGTH, stdin);

    // Check for common spam keywords
    char *spam_keywords[] = {"free", "viagra", "make money", "you have won", "click here"};
    int num_spam_keywords = sizeof(spam_keywords) / sizeof(char *);

    int is_spam = 0;
    for (int i = 0; i < num_spam_keywords; i++) {
        if (strstr(email.subject, spam_keywords[i]) != NULL || strstr(email.body, spam_keywords[i]) != NULL) {
            is_spam = 1;
            break;
        }
    }

    // Check for common spam phrases
    char *spam_phrases[] = {"Dear friend", "Please read this important message", "You have been selected", "Congratulations, you have won", "Click here to claim your prize"};
    int num_spam_phrases = sizeof(spam_phrases) / sizeof(char *);

    for (int i = 0; i < num_spam_phrases; i++) {
        if (strstr(email.body, spam_phrases[i]) != NULL) {
            is_spam = 1;
            break;
        }
    }

    // Check for excessive use of exclamation marks
    int num_exclamation_marks = 0;
    for (int i = 0; i < strlen(email.subject); i++) {
        if (email.subject[i] == '!') {
            num_exclamation_marks++;
        }
    }
    for (int i = 0; i < strlen(email.body); i++) {
        if (email.body[i] == '!') {
            num_exclamation_marks++;
        }
    }

    if (num_exclamation_marks > 5) {
        is_spam = 1;
    }

    // Check for suspicious sender addresses
    char *suspicious_sender_domains[] = {"@spam.com", "@viagra.com", "@makemoney.com"};
    int num_suspicious_sender_domains = sizeof(suspicious_sender_domains) / sizeof(char *);

    char *sender_address = strtok(email.subject, ":");
    if (sender_address != NULL) {
        for (int i = 0; i < num_suspicious_sender_domains; i++) {
            if (strstr(sender_address, suspicious_sender_domains[i]) != NULL) {
                is_spam = 1;
                break;
            }
        }
    }

    // Print the verdict
    if (is_spam) {
        printf("This email is spam.\n");
    } else {
        printf("This email is not spam.\n");
    }

    return 0;
}