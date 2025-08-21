//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in the input
#define MAX_WORDS 1000

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the function to compare two words
int compareWords(const void *a, const void *b) {
    const Word *word1 = (const Word *)a;
    const Word *word2 = (const Word *)b;
    return strcmp(word1->word, word2->word);
}

// Define the main function
int main() {
    // Get the input from the user
    char input[1000];
    printf("Enter the input text: ");
    fgets(input, sizeof(input), stdin);

    // Tokenize the input into words
    char *words[MAX_WORDS];
    int numWords = 0;
    char *token = strtok(input, " \n\t\r");
    while (token != NULL) {
        words[numWords++] = token;
        token = strtok(NULL, " \n\t\r");
    }

    // Count the occurrences of each word
    Word wordCounts[MAX_WORDS];
    int numWordCounts = 0;
    for (int i = 0; i < numWords; i++) {
        // Convert the word to lowercase
        char word[MAX_WORD_LENGTH];
        strcpy(word, words[i]);
        for (int j = 0; j < strlen(word); j++) {
            word[j] = tolower(word[j]);
        }

        // Check if the word is already in the word count list
        int found = 0;
        for (int j = 0; j < numWordCounts; j++) {
            if (strcmp(word, wordCounts[j].word) == 0) {
                wordCounts[j].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the word count list, add it
        if (!found) {
            strcpy(wordCounts[numWordCounts].word, word);
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
    }

    // Sort the word count list by word
    qsort(wordCounts, numWordCounts, sizeof(Word), compareWords);

    // Print the word count list
    printf("Word\tCount\n");
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}