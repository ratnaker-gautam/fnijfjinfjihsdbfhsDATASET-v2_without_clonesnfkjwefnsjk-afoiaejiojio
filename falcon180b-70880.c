//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void initWords(Word words[], int numWords) {
    int i;
    for(i=0; i<numWords; i++) {
        int length = rand() % MAX_WORD_LENGTH + 1;
        words[i].length = length;
        strncpy(words[i].word, " ", MAX_WORD_LENGTH);
        int j;
        for(j=0; j<length; j++) {
            int letter = rand() % 26 + 'a';
            words[i].word[j] = letter;
        }
    }
}

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];
    int numWords = rand() % MAX_WORDS + 1;
    initWords(words, numWords);
    int totalWords = 0;
    int correctWords = 0;
    int numErrors = 0;
    int i;
    for(i=0; i<numWords; i++) {
        int length = words[i].length;
        char word[MAX_WORD_LENGTH];
        strncpy(word, words[i].word, length);
        word[length] = '\0';
        char userWord[MAX_WORD_LENGTH];
        printf("Type the word: %s\n", word);
        fgets(userWord, MAX_WORD_LENGTH, stdin);
        int j;
        for(j=0; j<length; j++) {
            if(userWord[j]!= word[j]) {
                numErrors++;
            }
        }
        if(numErrors == 0) {
            correctWords++;
        }
        totalWords++;
    }
    int accuracy = (float)correctWords / totalWords * 100;
    printf("You typed %d words with %d errors and %d correct words.\n", totalWords, numErrors, correctWords);
    printf("Your typing accuracy is %.2f%%\n", accuracy);
    return 0;
}