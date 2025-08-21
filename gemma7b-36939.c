//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: modular
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 10

typedef struct Word {
    char word[20];
    int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords() {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].frequency = 0;
    }
}

void addWord(char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    Word newWord;
    strcpy(newWord.word, word);
    newWord.frequency = 1;
    words[MAX_WORDS - 1] = newWord;
}

int main() {
    initializeWords();

    char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";

    char *wordsArray[] = {"quick", "brown", "fox", "jumps", "over", "lazy", "dog"};

    for (int i = 0; i < 7; i++) {
        addWord(wordsArray[i]);
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}