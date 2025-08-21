//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

// Structure to store a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

// Function to compare two words
int compareWords(const void *a, const void *b) {
    Word *w1 = (Word *)a;
    Word *w2 = (Word *)b;
    return strcmp(w1->word, w2->word);
}

// Main function
int main() {
    // Array to store the words
    Word words[MAX_WORDS];

    // Get the input text
    char text[10000];
    printf("Enter the text: ");
    fgets(text, 10000, stdin);

    // Tokenize the text and count the frequency of each word
    char *token = strtok(text, " ");
    int i = 0;
    while (token != NULL) {
        // Check if the word is already in the list
        int found = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(words[j].word, token) == 0) {
                words[j].frequency++;
                found = 1;
                break;
            }
        }

        // If the word is not in the list, add it
        if (!found) {
            strcpy(words[i].word, token);
            words[i].frequency = 1;
            i++;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Sort the words by frequency
    qsort(words, i, sizeof(Word), compareWords);

    // Print the words and their frequencies
    printf("The word frequencies are:\n");
    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", words[j].word, words[j].frequency);
    }

    return 0;
}