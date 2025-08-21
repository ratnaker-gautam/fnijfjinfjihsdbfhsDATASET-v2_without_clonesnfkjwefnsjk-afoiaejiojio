//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    return strcmp(word1->word, word2->word);
}

int main() {
    // Create an array to store the words
    Word words[MAX_WORDS];
    int numWords = 0;

    // Read the input text
    char text[100000];
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);

    // Tokenize the text into words
    char *token = strtok(text, " \n\t");
    while (token != NULL) {
        // Check if the word is already in the array
        int index = -1;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                index = i;
                break;
            }
        }

        // If the word is not in the array, add it
        if (index == -1) {
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
        } else {
            // If the word is already in the array, increment its count
            words[index].count++;
        }

        // Get the next token
        token = strtok(NULL, " \n\t");
    }

    // Sort the words by frequency
    qsort(words, numWords, sizeof(Word), compareWords);

    // Print the words and their frequencies
    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}