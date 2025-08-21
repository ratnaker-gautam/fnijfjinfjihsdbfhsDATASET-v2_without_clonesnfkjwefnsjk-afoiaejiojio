//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct Word {
    char word[MAX_WORD_LENGTH];
    int score;
} Word;

Word words[MAX_WORDS];

void initializeWords() {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].score = 0;
        words[i].word[0] = '\0';
    }
}

void addWord(char *word) {
    int i;
    for (i = 0; words[i].word[0] != '\0'; i++) {}
    strcpy(words[i].word, word);
    words[i].score = 0;
}

int checkWord(char *word) {
    int i;
    for (i = 0; words[i].word[0] != '\0'; i++) {
        if (strcmp(word, words[i].word) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    initializeWords();
    addWord("apple");
    addWord("banana");
    addWord("orange");
    addWord("grape");

    char wordToCheck[MAX_WORD_LENGTH];
    printf("Enter a word: ");
    scanf("%s", wordToCheck);

    if (checkWord(wordToCheck)) {
        printf("Word found!\n");
    } else {
        printf("Word not found.\n");
    }

    return 0;
}