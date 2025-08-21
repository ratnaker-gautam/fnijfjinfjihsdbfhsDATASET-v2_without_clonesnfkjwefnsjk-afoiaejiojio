//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];

void addWord(char *word) {
    int i = 0;
    for (i = 0; words[i].word && words[i].frequency; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    words[MAX_WORDS - 1].word = malloc(strlen(word) + 1);
    strcpy(words[MAX_WORDS - 1].word, word);
    words[MAX_WORDS - 1].frequency = 1;
}

void printWords(int n) {
    int i = 0;
    for (i = 0; i < n; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char input[256];

    // Initialize the word list
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].frequency = 0;
    }

    // Get the input from the player
    printf("Enter a word: ");
    scanf("%s", input);

    // Add the word to the list
    addWord(input);

    // Get the number of words from the player
    int n;
    printf("Enter the number of words you want to print: ");
    scanf("%d", &n);

    // Print the words
    printWords(n);

    return 0;
}