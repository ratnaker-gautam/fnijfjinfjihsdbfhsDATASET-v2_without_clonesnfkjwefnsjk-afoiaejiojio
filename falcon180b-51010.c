//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 20
#define MAX_LINE_LENGTH 100

typedef struct {
    char *word;
    int length;
} Word;

Word words[MAX_WORDS];
int numWords;

void generateWords() {
    srand(time(NULL));
    char *wordsToUse[] = {"Elementary", "My", "Dear", "Watson", "Sherlock", "Holmes", "Moriarty", "Irene", "Adler", "Lestrade"};
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = wordsToUse[rand() % 10];
        words[i].length = strlen(words[i].word);
    }
    numWords = MAX_WORDS;
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

void typeWords() {
    char input[MAX_LINE_LENGTH];
    for (int i = 0; i < numWords; i++) {
        printf("\nType '%s':\n", words[i].word);
        fgets(input, MAX_LINE_LENGTH, stdin);
        if (strlen(input)!= words[i].length) {
            printf("\nIncorrect length for '%s'.\n", words[i].word);
            return;
        }
        if (strcmp(input, words[i].word)!= 0) {
            printf("\nIncorrect word typed for '%s'.\n", words[i].word);
            return;
        }
    }
    printf("\nCongratulations! You have successfully typed all the words.\n");
}

int main() {
    generateWords();
    printWords();
    typeWords();
    return 0;
}