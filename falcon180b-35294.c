//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    char word[MAX_WORD_LENGTH];
    char ch;
    int wordLength = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[wordLength++] = tolower(ch);
        } else {
            word[wordLength] = '\0';
            if (wordLength > 0) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached\n");
                    break;
                }
                WordFrequency* newWord = &words[numWords++];
                strcpy(newWord->word, word);
                newWord->frequency = 1;
            }
            wordLength = 0;
        }
    }

    if (wordLength > 0) {
        if (numWords >= MAX_WORDS) {
            printf("Maximum number of words reached\n");
        } else {
            WordFrequency* newWord = &words[numWords++];
            strcpy(newWord->word, word);
            newWord->frequency = 1;
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}