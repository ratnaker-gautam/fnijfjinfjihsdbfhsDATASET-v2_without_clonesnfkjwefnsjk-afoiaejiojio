//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

int main() {
    // Read the input text file
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Create an array to store the words
    Word words[MAX_WORDS];
    int numWords = 0;

    // Read the words from the input file
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, inputFile) != NULL) {
        // Split the line into words
        char *word = strtok(line, " \n\t");
        while (word != NULL) {
            // Convert the word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Find the word in the array
            int index = -1;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    index = i;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (index == -1) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            } else {
                // If the word is already in the array, increment its count
                words[index].count++;
            }

            // Get the next word
            word = strtok(NULL, " \n\t");
        }
    }

    // Close the input file
    fclose(inputFile);

    // Sort the words by frequency
    qsort(words, numWords, sizeof(Word), compareWords);

    // Print the words and their frequencies
    printf("Word Frequency Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}