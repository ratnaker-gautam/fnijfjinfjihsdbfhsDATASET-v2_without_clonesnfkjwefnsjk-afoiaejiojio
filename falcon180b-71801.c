//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define WORD_SIZE 20

// Function to count the frequency of each word
void countWords(char* text, int* wordCounts) {
    char word[WORD_SIZE];
    char* token;
    int i = 0;

    // Tokenize the text into words
    token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        strcpy(word, token);
        word[strcspn(word, "0123456789")] = '\0'; // Remove any numbers from the end of the word
        i++;

        // Check if the word is already in the wordCounts array
        int j;
        for (j = 0; j < i; j++) {
            if (strcmp(word, wordCounts[j]) == 0) {
                wordCounts[j]++;
                break;
            }
        }

        // If the word is not in the array, add it
        if (j == i) {
            strcpy(wordCounts[i], word);
            wordCounts[i+1] = 1;
            i++;
        }

        token = strtok(NULL, ",.?!;:");
    }
}

// Function to print the word counts in descending order
void printWordCounts(int* wordCounts, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i], wordCounts[i+1]);
    }
}

// Function to generate a word cloud image
void generateWordCloud(char* text, int* wordCounts, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s ", wordCounts[i]);
    }
}

int main() {
    char text[MAX_WORDS];
    int wordCounts[MAX_WORDS * 2]; // Each word takes up two slots in the array (word and frequency)
    int numWords = 0;

    // Read in the text
    printf("Enter the text:\n");
    fgets(text, MAX_WORDS, stdin);

    // Count the frequency of each word
    countWords(text, wordCounts);
    numWords = strlen(text);

    // Print the word counts in descending order
    printf("Word Counts:\n");
    printWordCounts(wordCounts, numWords);

    // Generate a word cloud image
    printf("\nWord Cloud:\n");
    generateWordCloud(text, wordCounts, numWords);

    return 0;
}