//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_THRESHOLD 5

// Function to normalize a string, making it lower case and removing punctuations
void normalize(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i]) || isspace(str[i])) {
            temp[j++] = tolower(str[i]);
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

// Function to count the occurrence of a word in the message
int countWord(const char *message, const char *word) {
    int count = 0;
    const char *pos = message;

    while ((pos = strstr(pos, word)) != NULL) {
        count++;
        pos += strlen(word);
    }
    return count;
}

// Function to detect spam based on a list of spam words and messages
int isSpam(char messages[MAX_MESSAGES][MAX_LENGTH], int messageCount, char namedSpamWords[][MAX_LENGTH], int spamWordCount) {
    for (int i = 0; i < messageCount; i++) {
        char normalizedMessage[MAX_LENGTH];
        strcpy(normalizedMessage, messages[i]);
        normalize(normalizedMessage);

        int spamCount = 0;
        for (int j = 0; j < spamWordCount; j++) {
            char *spamWord = namedSpamWords[j];
            char tempSpamWord[MAX_LENGTH];
            normalize(spamWord);

            spamCount += countWord(normalizedMessage, tempSpamWord);
            if (spamCount >= SPAM_THRESHOLD) {
                return 1; // Found a spam message
            }
        }
    }
    return 0; // No spam message found
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH] = {
        "Congratulations! You have won a $1000 Walmart gift card!!!",
        "Call now and earn money fast!",
        "Dear user, your account is in danger. Please verify your information!",
        "Hello! How have you been? Hope you are doing well.",
        "Special promotion just for you! Win an iPhone!",
        "Don't miss out on this great opportunity to make money!",
        "A friend just forwarded you this message.",
        "The meeting is scheduled for tomorrow at 10 AM."
    };
    
    char spamWords[][MAX_LENGTH] = {
        "win",
        "congratulations",
        "call now",
        "earn money",
        "promotion",
        "special",
        "account danger",
        "make money"
    };

    int totalMessages = 8;
    int totalSpamWords = 8;

    if (isSpam(messages, totalMessages, spamWords, totalSpamWords)) {
        printf("Spam detected in messages!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}