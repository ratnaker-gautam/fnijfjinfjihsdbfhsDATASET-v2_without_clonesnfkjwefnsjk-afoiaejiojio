//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to store word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordCount;

// Function declarations
void toLowerCase(char *str);
int findWordIndex(WordCount *wordCounts, int numWords, const char *word);
void addWord(WordCount *wordCounts, int *numWords, const char *word);
void printWordCounts(WordCount *wordCounts, int numWords);

// Main function: where the magic happens (and the fun)
int main() {
    FILE *file;
    char filename[100];
    
    printf("Welcome to the Wacky Word Frequency Counter!\n");
    printf("Type in the filename (with the extension) to unlock the power of words!:\n");
    scanf("%99s", filename);

    // Let's try to open the file
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Oops! I couldn't find the file, do I need to get glasses?\n");
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    char word[MAX_WORD_LENGTH];

    // Read the file and embark on the quest for word frequencies
    printf("Reading the file... Please hold onto your hats!\n");
    while (fscanf(file, "%99s", word) == 1) {
        toLowerCase(word); // Make everything uniform like a school uniform day!
        
        // Let's check if this delightful word is already counted
        int index = findWordIndex(wordCounts, numWords, word);
        if (index != -1) {
            // The word was found, let's give it a boost in frequency
            wordCounts[index].frequency++;
        } else {
            // The word was a newcomer, welcome to the party!
            addWord(wordCounts, &numWords, word);
            printf("New word '%s' joined the party! 🎉\n", word);
        }
    }

    fclose(file);
    
    // Time to print out the word frequencies
    printf("\nHere's the word frequency report, presented by: Word Frequency Inc.!\n");
    printWordCounts(wordCounts, numWords);
    
    return 0; // Let's exit gracefully, unlike my last relationship.
}

// Convert a string to lowercase to make it uniform
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Find the index of the word in the collected words
int findWordIndex(WordCount *wordCounts, int numWords, const char *word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i; // Found the word, index to the rescue!
        }
    }
    return -1; // Not found, like my other sock!
}

// Add a new word to the collection
void addWord(WordCount *wordCounts, int *numWords, const char *word) {
    if (*numWords < MAX_WORDS) {
        strcpy(wordCounts[*numWords].word, word);
        wordCounts[*numWords].frequency = 1; // First time in, let's party!
        (*numWords)++;
    } else {
        printf("Yikes! Too many words, it's a word jam! Can't add anymore!\n");
    }
}

// Print the word counts in a snazzy format
void printWordCounts(WordCount *wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("Word: '%s' - Frequency: %d\n", wordCounts[i].word, wordCounts[i].frequency);
    }
    printf("Thank you for using our service! Please come again, I promise I won’t forget your file next time!\n");
}