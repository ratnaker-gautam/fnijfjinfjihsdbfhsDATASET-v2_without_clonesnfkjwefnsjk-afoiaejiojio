//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    // Create an array of words.
    Word words[MAX_WORDS];

    // Initialize the array of words.
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Read the input file.
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the words from the input file.
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        // Convert the word to lowercase.
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Find the word in the array of words.
        int index = -1;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(words[i].word, word) == 0) {
                index = i;
                break;
            }
        }

        // If the word is not in the array of words, add it to the array.
        if (index == -1) {
            strcpy(words[index].word, word);
            words[index].count = 1;
        } else {
            // If the word is already in the array of words, increment its count.
            words[index].count++;
        }
    }

    // Close the input file.
    fclose(file);

    // Sort the array of words.
    qsort(words, MAX_WORDS, sizeof(Word), compare_words);

    // Print the array of words.
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return EXIT_SUCCESS;
}