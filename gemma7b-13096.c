//Gemma-7B DATASET v1.0 Category: Word Count Tool ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int count;
} Word;

Word words[MAX_WORDS];

void addWord(char *word) {
    int i = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word == NULL) {
            words[i].word = strdup(word);
            words[i].count = 1;
            return;
        } else if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    // If no space, allocate new memory
    words[MAX_WORDS - 1].word = strdup(word);
    words[MAX_WORDS - 1].count = 1;
}

int main() {
    char word[20];

    // Initialize the word list
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Get the word from the user
    printf("Enter a word: ");
    scanf("%s", word);

    // Add the word to the list
    addWord(word);

    // Print the word count
    printf("Word count: %d\n", words[0].count);

    return 0;
}