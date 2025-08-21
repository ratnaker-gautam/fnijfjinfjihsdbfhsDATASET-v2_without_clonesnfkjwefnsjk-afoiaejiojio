//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: sophisticated
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 1000

typedef struct Word {
    char word[20];
    int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords() {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].frequency = 0;
    }
}

void addWord(char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0] == '\0') {
            strcpy(words[i].word, word);
            words[i].frequency = 1;
            return;
        } else if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    // If no space found, add a new word
    initializeWords();
    addWord(word);
}

int main() {
    initializeWords();
    addWord("hello");
    addWord("world");
    addWord("how");
    addWord("are");
    addWord("you");

    printf("Word list:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0] != '\0') {
            printf("%s - %d\n", words[i].word, words[i].frequency);
        }
    }

    return 0;
}