//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];

void addWord(char *word) {
    Word *newWord = NULL;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word == NULL) {
            newWord = &words[i];
            break;
        }
    }

    if (newWord == NULL) {
        return;
    }

    newWord->word = strdup(word);
    newWord->frequency = 1;
}

void incrementWord(char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL && strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    addWord(word);
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";

    addWord("quick");
    incrementWord("quick");
    incrementWord("brown");
    incrementWord("fox");
    incrementWord("jumps");
    incrementWord("lazy");

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }

    return 0;
}