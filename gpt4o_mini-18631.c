//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define WORDS 10
#define BUFFER 512

// Function Declarations
void Quagmire(char *input);
int Grumble(char *word, char *spamlist[]);
int CountWords(char *str);

int main() {
    char buffer[BUFFER];
    
    printf("Enter your text (end with Ctrl+D):\n");

    while (fgets(buffer, BUFFER, stdin)) {
        Quagmire(buffer);
    }

    return 0;
}

// Analyze the input string for spam keywords
void Quagmire(char *input) {
    char *spamlist[WORDS] = {"free", "winner", "money", "click", "subscribe", "buy now", "limited time", "offer", "guarantee", "cash"};
    int spamCount = 0;
    char *token = strtok(input, " \n");

    while (token != NULL) {
        spamCount += Grumble(token, spamlist);
        token = strtok(NULL, " \n");
    }

    if (spamCount > 0) {
        printf("[ALERT]: Detected %d spam words in your input.\n", spamCount);
    } else {
        printf("[INFO]: No spam detected in your input.\n");
    }
}

// Check each word against the spam list
int Grumble(char *word, char *spamlist[]) {
    for (int i = 0; i < WORDS; i++) {
        if (strcasecmp(word, spamlist[i]) == 0) {
            return 1; // Match found
        }
    }
    return 0; // No match
}

// Count the total number of words in the input string (not used but provided as utility)
int CountWords(char *str) {
    int count = 0;
    char *token = strtok(str, " \n");

    while (token != NULL) {
        count++;
        token = strtok(NULL, " \n");
    }

    return count;
}