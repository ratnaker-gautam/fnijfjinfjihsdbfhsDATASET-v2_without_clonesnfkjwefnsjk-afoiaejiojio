//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWordCount(const void *a, const void *b) {
    const WordCount *wc1 = (const WordCount *)a;
    const WordCount *wc2 = (const WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file for reading.
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Create an array to store the word counts.
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    // Read the file line by line.
    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Tokenize the line into words.
        char *word = strtok(line, " \t\n");
        while (word != NULL) {
            // Convert the word to lowercase.
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if the word is already in the array.
            int index = -1;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    index = i;
                    break;
                }
            }

            // If the word is not in the array, add it.
            if (index == -1) {
                assert(numWords < MAX_WORDS);
                wordCounts[numWords].word = strdup(word);
                wordCounts[numWords].count = 0;
                numWords++;
            }

            // Increment the count of the word.
            wordCounts[index].count++;

            // Get the next word.
            word = strtok(NULL, " \t\n");
        }
    }

    // Close the file.
    fclose(file);

    // Sort the array of word counts.
    qsort(wordCounts, numWords, sizeof(WordCount), compareWordCount);

    // Print the word counts.
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Free the memory allocated for the word counts.
    for (int i = 0; i < numWords; i++) {
        free(wordCounts[i].word);
    }

    return EXIT_SUCCESS;
}