//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of words to count
#define MAX_WORDS 1000

// Define the maximum length of a word
#define MAX_WORD_LENGTH 20

// Define the structure of a word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Define the array of word counts
WordCount wordCounts[MAX_WORDS];

// Define the number of words in the array
int numWords = 0;

// Define the function to compare two words
int compareWords(const void *a, const void *b) {
    WordCount *wa = (WordCount *)a;
    WordCount *wb = (WordCount *)b;
    return strcmp(wa->word, wb->word);
}

// Define the function to count the words in a file
void countWords(FILE *file) {
    // Read the file character by character
    char c;
    while ((c = fgetc(file)) != EOF) {
        // If the character is a letter, add it to the current word
        if (isalpha(c)) {
            wordCounts[numWords].word[strlen(wordCounts[numWords].word)] = c;
            wordCounts[numWords].word[strlen(wordCounts[numWords].word) + 1] = '\0';
        }
        // If the character is not a letter, increment the count for the current word
        else {
            wordCounts[numWords].count++;
            numWords++;
        }
    }
}

// Define the function to print the word counts
void printWordCounts() {
    // Sort the word counts in ascending order by word
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print the word counts
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

// Define the main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    // Count the words in the file
    countWords(file);

    // Close the file
    fclose(file);

    // Print the word counts
    printWordCounts();

    return 0;
}