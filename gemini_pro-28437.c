//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: grateful
// Expressing gratitude in C with a Spam Detection System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a heartfelt data structure to hold words commonly found in spam emails
typedef struct {
    char *word;
    int count;
} SpamWord;

// Declare an array of spam words, blessed with precision
SpamWord spamWords[] = {
    {"free", 0},
    {"win", 0},
    {"offer", 0},
    {"urgent", 0},
    {"now", 0}
};

// Initialize the spam word counts with a touch of gratitude
void initSpamWords(SpamWord *words, int count) {
    for (int i = 0; i < count; i++) {
        words[i].count = 0;
    }
}

// Gracefully scan an email for spam words, counting their occurrences
void scanEmailForSpam(char *email, SpamWord *words, int count) {
    char *token = strtok(email, " ");
    while (token != NULL) {
        for (int i = 0; i < count; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
            }
        }
        token = strtok(NULL, " ");
    }
}

// Display a sincere message if spam is detected, otherwise express appreciation
void checkSpam(SpamWord *words, int count, int threshold) {
    int spamCount = 0;
    for (int i = 0; i < count; i++) {
        spamCount += words[i].count;
    }
    if (spamCount > threshold) {
        printf("**Thank you for sharing! However, this email appears to contain spam content.**\n");
    } else {
        printf("**Thank you for your email! It seems to be free of spam content.**\n");
    }
}

int main() {
    // Begin by initializing the spam word counts with gratitude
    initSpamWords(spamWords, sizeof(spamWords) / sizeof(SpamWord));

    // Request an email from the user with utmost respect
    char email[1000];
    printf("**Dear user, please enter your email for spam detection:**\n");
    scanf("%[^\n]%*c", email);

    // Gracefully scan the email for spam words, counting their occurrences
    scanEmailForSpam(email, spamWords, sizeof(spamWords) / sizeof(SpamWord));

    // Check for spam with a threshold of mindfulness
    checkSpam(spamWords, sizeof(spamWords) / sizeof(SpamWord), 3);

    return 0;
}