//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void loveAffair(Word *words, int *uniqueCount) {
    printf("In this resplendent romance of language, we, the words, shall waltz together...\n");
    printf("Let us count the words of love nestled within your prose, dear heart!\n");

    for (int i = 0; i < *uniqueCount; i++) {
        printf("The word '%s' has captured the affection of %d hearts.\n", words[i].word, words[i].count);
    }
}

void addWord(Word *words, int *uniqueCount, const char *newWord) {
    for (int i = 0; i < *uniqueCount; i++) {
        if (strcmp(words[i].word, newWord) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*uniqueCount].word, newWord);
    words[*uniqueCount].count = 1;
    (*uniqueCount)++;
}

int main() {
    Word words[MAX_WORDS];
    int uniqueCount = 0;

    char input[1000];
    printf("Oh beloved, whisper your words to me: ");
    fgets(input, sizeof(input), stdin);
    
    char *token = strtok(input, " \n");
    
    printf("As I sift through the words, each linger like a sweet caress...\n");
    
    while (token != NULL) {
        // Normalize the word by converting it to lowercase
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        
        addWord(words, &uniqueCount, token);
        token = strtok(NULL, " \n");
    }

    loveAffair(words, &uniqueCount);
    
    return 0;
}