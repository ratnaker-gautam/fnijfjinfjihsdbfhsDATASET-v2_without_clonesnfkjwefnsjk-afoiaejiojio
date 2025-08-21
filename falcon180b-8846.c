//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_MESSAGE_LENGTH 1000

// Function to tokenize a message into words
void tokenize(char* message, char words[MAX_WORD_LENGTH][MAX_MESSAGE_LENGTH]) {
    int wordCount = 0;
    char* currentWord = strtok(message, " ");
    while (currentWord!= NULL) {
        strncpy(words[wordCount], currentWord, MAX_MESSAGE_LENGTH);
        wordCount++;
        currentWord = strtok(NULL, " ");
    }
}

// Function to check if a word is a spam word
int isSpamWord(char* word) {
    char spamWords[10][MAX_MESSAGE_LENGTH] = {"viagra", "cialis", "levitra", "free", "money", "earn", "work", "online", "discount", "sale"};
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(word, spamWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a message is spam
int isSpam(char* message) {
    char words[MAX_WORD_LENGTH][MAX_MESSAGE_LENGTH];
    int wordCount = 0;
    int spamWordCount = 0;
    tokenize(message, words);
    while (wordCount < MAX_WORD_LENGTH) {
        if (isSpamWord(words[wordCount])) {
            spamWordCount++;
        }
        wordCount++;
    }
    if (spamWordCount >= 3) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    if (isSpam(message)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }
    return 0;
}