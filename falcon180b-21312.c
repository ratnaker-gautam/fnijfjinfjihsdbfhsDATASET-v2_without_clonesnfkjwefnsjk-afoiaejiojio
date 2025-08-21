//Falcon-180B DATASET v1.0 Category: Educational ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Structure to store each word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Function to compare two words
int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *) a;
    Word *wordB = (Word *) b;

    return strcmp(wordA->word, wordB->word);
}

// Function to read words from a file
int readWordsFromFile(const char *filename, Word *words) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    int numWords = 0;

    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.!?;:");

        while (word!= NULL) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    return 0;
}

// Function to print the word count
void printWordCount(Word *words, int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Main function
int main(int argc, char *argv[]) {
    Word words[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if (readWordsFromFile(argv[1], words)!= 0) {
        return 1;
    }

    printWordCount(words, numWords);

    return 0;
}