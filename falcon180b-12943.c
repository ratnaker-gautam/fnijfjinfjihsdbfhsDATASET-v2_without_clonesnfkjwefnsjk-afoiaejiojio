//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

// Function to remove punctuation from a string
void removePunctuation(char *str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (!ispunct(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

// Function to split a string into words
int splitString(char *str, char **words) {
    char *token;
    int numWords = 0;

    token = strtok(str, " ");
    while (token!= NULL) {
        words[numWords++] = token;
        token = strtok(NULL, " ");
        if (numWords >= MAX_WORDS) {
            break;
        }
    }

    return numWords;
}

// Function to calculate the frequency of each word
void calculateFrequencies(char **words, int numWords, int *frequencies) {
    int i;
    for (i = 0; i < numWords; i++) {
        frequencies[i] = 1;
    }
    for (i = 0; i < numWords - 1; i++) {
        if (strcmp(words[i], words[i+1]) == 0) {
            frequencies[i]++;
        }
    }
}

// Function to determine if a message is spam
int isSpam(int *frequencies, int numWords) {
    int i;
    int spamWords = 0;

    for (i = 0; i < numWords; i++) {
        if (frequencies[i] > 1) {
            spamWords++;
        }
    }

    return (spamWords >= 3);
}

int main() {
    char input[1000];
    char *words[MAX_WORDS];
    int frequencies[MAX_WORDS];
    int numWords;

    // Read input message
    printf("Enter message: ");
    fgets(input, sizeof(input), stdin);

    // Remove punctuation and split into words
    removePunctuation(input);
    numWords = splitString(input, words);

    // Calculate frequency of each word
    calculateFrequencies(words, numWords, frequencies);

    // Determine if message is spam
    if (isSpam(frequencies, numWords)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}