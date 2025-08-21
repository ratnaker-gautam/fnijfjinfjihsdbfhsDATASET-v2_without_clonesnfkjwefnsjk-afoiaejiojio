//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: innovative
// C Spam Detection System:

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Constants
#define MAX_WORDS 100
#define MAX_WORD_LEN 25
#define MIN_SPAM_WORDS 5

// Data structures
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

// Global variables
Word spamWords[MAX_WORDS];
int numSpamWords = 0;

// Function declarations
int loadSpamWords(char *filename);
int isSpam(char *message);
void printSpamWords();

// Main function
int main() {
    // Load the spam word list
    if (loadSpamWords("spam_words.txt") < 0) {
        printf("Error loading spam word list.\n");
        return 1;
    }

    // Get the user's message
    char message[1024];
    printf("Enter your message: ");
    fgets(message, sizeof(message), stdin);

    // Check if the message is spam
    if (isSpam(message)) {
        printf("Your message is spam.\n");
    } else {
        printf("Your message is not spam.\n");
    }

    // Print the spam words
    printSpamWords();

    return 0;
}

// Load the spam word list
int loadSpamWords(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[MAX_WORD_LEN];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strlen(line) > 0 && line[strlen(line) - 1] == '\n') {
            line[strlen(line) - 1] = '\0';
        }
        strcpy(spamWords[numSpamWords].word, line);
        spamWords[numSpamWords].count = 0;
        numSpamWords++;
    }

    fclose(fp);

    return 0;
}

// Check if the message is spam
int isSpam(char *message) {
    int numSpamWordsFound = 0;

    // Convert the message to lowercase
    for (int i = 0; i < strlen(message); i++) {
        message[i] = tolower(message[i]);
    }

    // Check each word in the message against the spam word list
    char *word = strtok(message, " ");
    while (word != NULL) {
        for (int i = 0; i < numSpamWords; i++) {
            if (strcmp(word, spamWords[i].word) == 0) {
                spamWords[i].count++;
                numSpamWordsFound++;
                break;
            }
        }
        word = strtok(NULL, " ");
    }

    // Return true if the message contains at least MIN_SPAM_WORDS spam words
    return numSpamWordsFound >= MIN_SPAM_WORDS;
}

// Print the spam words
void printSpamWords() {
    printf("Spam words:\n");
    for (int i = 0; i < numSpamWords; i++) {
        printf("%s (%d)\n", spamWords[i].word, spamWords[i].count);
    }
}