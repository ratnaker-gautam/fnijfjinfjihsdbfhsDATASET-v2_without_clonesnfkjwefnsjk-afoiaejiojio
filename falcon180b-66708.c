//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initWords(WordFrequency words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].frequency = 0;
    }
}

int compareWords(const void *a, const void *b) {
    WordFrequency wordA = *(WordFrequency *)a;
    WordFrequency wordB = *(WordFrequency *)b;

    return strcmp(wordA.word, wordB.word);
}

void countWords(FILE *file, WordFrequency words[]) {
    char word[MAX_WORD_LENGTH];
    char ch;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            strcpy(word, "");
            ungetc(ch, file);

            while ((ch = fgetc(file))!= EOF && isalpha(ch)) {
                strcat(word, tolower(ch));
            }

            if (strlen(word) > 0) {
                WordFrequency *foundWord = bsearch(word, words, MAX_WORDS, sizeof(WordFrequency), compareWords);

                if (foundWord == NULL) {
                    if (words[0].word[0] == '\0') {
                        strcpy(words[0].word, word);
                    } else {
                        printf("Error: Maximum number of words reached.\n");
                        exit(1);
                    }
                } else {
                    foundWord->frequency++;
                }
            }
        }
    }

    qsort(words, MAX_WORDS, sizeof(WordFrequency), compareWords);
}

void printWords(WordFrequency words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    initWords(words);

    countWords(file, words);
    printWords(words);

    fclose(file);

    return 0;
}