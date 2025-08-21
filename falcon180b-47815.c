//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 50
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[1000];
    char word[MAX_WORD_SIZE];
    char* token;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    // Initialize all word counts to zero
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        words[i].count = 0;
    }

    // Read input from user
    printf("Enter some text: ");
    fgets(input, sizeof(input), stdin);

    // Tokenize input into words
    token = strtok(input, " ");
    while (token!= NULL) {
        // Convert word to lowercase
        strcpy(word, token);
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Check if word is too long
        if (strlen(word) > MAX_WORD_SIZE) {
            printf("Error: Word '%s' is too long.\n", word);
            exit(1);
        }

        // Check if word is already in the word count array
        WordCount* wordCount = bsearch(word, words, numWords, sizeof(WordCount), compareWords);
        if (wordCount == NULL) {
            // Add new word to array
            wordCount = &words[numWords++];
            strcpy(wordCount->word, word);
            wordCount->count = 1;
        } else {
            // Increment count for existing word
            wordCount->count++;
        }

        // Get next token
        token = strtok(NULL, " ");
    }

    // Print word count for each word
    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}