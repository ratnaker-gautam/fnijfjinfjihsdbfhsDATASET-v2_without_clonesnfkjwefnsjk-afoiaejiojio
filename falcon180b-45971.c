//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 10

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;
    return wordB->frequency - wordA->frequency;
}

int main() {
    char text[1000000];
    Word words[MAX_WORDS];
    int numWords = 0;
    FILE *inputFile;
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }
    while (fgets(text, sizeof(text), inputFile)!= NULL) {
        int textLength = strlen(text);
        for (int i = 0; i < textLength; i++) {
            if (isalpha(text[i])) {
                int wordLength = 0;
                char word[WORD_LENGTH];
                while (isalpha(text[i + wordLength]) && wordLength < WORD_LENGTH) {
                    word[wordLength] = tolower(text[i + wordLength]);
                    wordLength++;
                }
                word[wordLength] = '\0';
                for (int j = 0; j < numWords; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].frequency++;
                        break;
                    }
                }
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                numWords++;
            }
        }
    }
    fclose(inputFile);
    qsort(words, numWords, sizeof(Word), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
    return 0;
}