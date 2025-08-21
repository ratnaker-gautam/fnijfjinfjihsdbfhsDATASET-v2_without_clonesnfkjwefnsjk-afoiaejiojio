//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct _WordCount {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *word1 = (const WordCount *)a;
    const WordCount *word2 = (const WordCount *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    // Allocate memory for the word count array
    const int MAX_WORDS = 1000;
    WordCount *wordCountArray = (WordCount *)malloc(sizeof(WordCount) * MAX_WORDS);
    if (wordCountArray == NULL) {
        fprintf(stderr, "Error allocating memory for word count array.\n");
        return EXIT_FAILURE;
    }

    // Initialize the word count array
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCountArray[i].word = NULL;
        wordCountArray[i].count = 0;
    }

    // Read the input file
    FILE *inFile = fopen("input.txt", "r");
    if (inFile == NULL) {
        fprintf(stderr, "Error opening input file.\n");
        free(wordCountArray);
        return EXIT_FAILURE;
    }

    // Process the input file
    char word[101];
    while (fscanf(inFile, "%100s", word) != EOF) {
        // Remove punctuation from the word
        for (int i = 0; word[i] != '\0'; i++) {
            if (ispunct(word[i])) {
                word[i] = '\0';
                break;
            }
        }

        // Convert the word to lowercase
        for (int i = 0; word[i] != '\0'; i++) {
            word[i] = tolower(word[i]);
        }

        // Find the word in the word count array
        int index = -1;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, wordCountArray[i].word) == 0) {
                index = i;
                break;
            }
        }

        // If the word is not in the word count array, add it
        if (index == -1) {
            for (int i = 0; i < MAX_WORDS; i++) {
                if (wordCountArray[i].word == NULL) {
                    wordCountArray[i].word = strdup(word);
                    wordCountArray[i].count = 1;
                    break;
                }
            }
        }
        // Otherwise, increment the word's count
        else {
            wordCountArray[index].count++;
        }
    }

    // Close the input file
    fclose(inFile);

    // Sort the word count array
    qsort(wordCountArray, MAX_WORDS, sizeof(WordCount), compareWords);

    // Print the word count array
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCountArray[i].word != NULL) {
            printf("%s: %d\n", wordCountArray[i].word, wordCountArray[i].count);
            free(wordCountArray[i].word);
        }
    }

    // Free the memory allocated for the word count array
    free(wordCountArray);

    return EXIT_SUCCESS;
}