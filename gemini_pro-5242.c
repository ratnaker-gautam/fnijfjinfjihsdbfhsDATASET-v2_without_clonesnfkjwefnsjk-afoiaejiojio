//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Spam keywords and phrases
char *spam_keywords[] = {
    "free", "money", "win", "lottery", "bonus",
    "cash", "special", "offer", "limited time", "act now",
    "click here", "subscribe", "unsubscribe", "remove me",
    "email virus", "computer virus", "malware", "phishing",
    "spam", "junk mail", "scam", "fraud", "illegal"
};

// Spam detection function
bool detect_spam(char *email) {
    int i, j;
    char *token;
    bool found = false;

    // Convert email to lowercase and tokenize it
    char *lower_email = strdup(email);
    for (i = 0; lower_email[i]; i++) {
        lower_email[i] = tolower(lower_email[i]);
    }
    token = strtok(lower_email, " ");

    // Compare each token with spam keywords
    while (token != NULL) {
        for (j = 0; j < sizeof(spam_keywords) / sizeof(char *); j++) {
            if (strcmp(token, spam_keywords[j]) == 0) {
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
        token = strtok(NULL, " ");
    }

    free(lower_email);
    return found;
}

int main() {
    // Input email
    char email[] = "Dear User,\n\nWe are pleased to announce that you have won the grand prize of $1,000,000 in our exclusive lottery drawing. To claim your prize, simply click on the link below and enter your personal information.\n\nwww.claimyourprize.com\n\nThank you,\nThe Lottery Team";

    // Detect spam
    if (detect_spam(email)) {
        printf("This email is spam.\n");
    } else {
        printf("This email is not spam.\n");
    }

    return 0;
}