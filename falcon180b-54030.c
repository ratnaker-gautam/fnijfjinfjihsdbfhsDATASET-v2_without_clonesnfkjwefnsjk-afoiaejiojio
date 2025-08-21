//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

bool compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word) < 0;
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[wordLength] = tolower(ch);
            wordLength++;
        } else {
            if (wordLength > 0) {
                word[wordLength] = '\0';
                for (i = 0; i < numWords; i++) {
                    if (strcmp(word, words[i].word) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }
                if (i == numWords) {
                    if (numWords >= MAX_WORDS) {
                        printf("Maximum number of words reached\n");
                        fclose(file);
                        return 1;
                    }
                    strcpy(words[numWords].word, word);
                    words[numWords].frequency = 1;
                    numWords++;
                }
                wordLength = 0;
            }
        }
    }

    if (wordLength > 0) {
        word[wordLength] = '\0';
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].frequency++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                fclose(file);
                return 1;
            }
            strcpy(words[numWords].word, word);
            words[numWords].frequency = 1;
            numWords++;
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}