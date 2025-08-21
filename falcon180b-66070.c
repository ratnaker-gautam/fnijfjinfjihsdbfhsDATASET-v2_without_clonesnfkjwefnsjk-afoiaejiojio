//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 10

typedef struct {
    char word[MAX_WORD_LEN];
    int length;
} Word;

void generateWords(Word* words) {
    srand(time(NULL));
    const char* vowels = "aeiouAEIOU";
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = rand() % 26 + 'a';
        for (int j = 1; j < MAX_WORD_LEN; j++) {
            if (rand() % 2 == 0) {
                words[i].word[j] = vowels[rand() % strlen(vowels)];
            } else {
                words[i].word[j] = rand() % 26 + 'a';
            }
        }
        words[i].length = rand() % (MAX_WORD_LEN - 3) + 3;
    }
}

void displayWords(Word* words, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s ", words[i].word);
    }
}

int main() {
    Word words[MAX_WORDS];
    generateWords(words);
    int numWords = rand() % MAX_WORDS + 1;
    printf("Type the following %d words:\n", numWords);
    displayWords(words, numWords);
    int correctWords = 0;
    for (int i = 0; i < numWords; i++) {
        char input[MAX_WORD_LEN];
        scanf("%s", input);
        if (strcmp(input, words[i].word) == 0) {
            correctWords++;
        }
    }
    printf("You typed %d out of %d words correctly.\n", correctWords, numWords);
    return 0;
}