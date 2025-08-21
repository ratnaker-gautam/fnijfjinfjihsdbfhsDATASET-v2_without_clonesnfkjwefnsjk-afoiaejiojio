//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Surprised array of spam words.
char *spam_words[] = {
    "FREE", "WIN", "MONEY", "URGENT", "NOW", "ACT",
    "CALL", "EMAIL", "CLICK", "OFFER", "LIMITED",
    "GUARANTEED", "AMAZING", "SENSATIONAL", "STUNNING",
    "INCREDIBLE", "MIRACLE", "LIFE-CHANGING", "REVOLUTIONARY",
    "GROUNDBREAKING", "CUTTING-EDGE", "STATE-OF-THE-ART"
};
#define SPAM_WORDS_COUNT (sizeof(spam_words) / sizeof(char *))

// Surprised function to calculate spam score.
int calculate_spam_score(char *message) {
    int score = 0;
    char *token = strtok(message, " ,.");
    while (token != NULL) {
        for (int i = 0; i < SPAM_WORDS_COUNT; i++) {
            if (strcmp(token, spam_words[i]) == 0) {
                score++;
            }
        }
        token = strtok(NULL, " ,.");
    }
    return score;
}

// Surprised main function to check if message is spam.
int main() {
    // Get message from user.
    char message[1024];
    printf("Enter message: ");
    scanf("%[^\n]%*c", message);

    // Calculate spam score.
    int score = calculate_spam_score(message);
    printf("Spam score: %d\n", score);

    // Check if message is spam.
    if (score >= 3) {
        printf("Message is likely spam.\n");
    } else {
        printf("Message is likely not spam.\n");
    }

    return 0;
}