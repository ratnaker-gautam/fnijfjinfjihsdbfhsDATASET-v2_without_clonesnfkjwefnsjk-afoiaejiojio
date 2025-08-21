//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

void printWordFrequency(WordFrequency *wordFrequency, int wordCount) {
    qsort(wordFrequency, wordCount, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency wordFrequency[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            int wordLength = 1;

            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                word[wordLength] = tolower(ch);
                wordLength++;
            }

            word[wordLength] = '\0';

            for (int i = 0; i < wordCount; i++) {
                if (strcmp(wordFrequency[i].word, word) == 0) {
                    wordFrequency[i].frequency++;
                    break;
                }
            }

            if (wordCount >= MAX_WORDS) {
                printf("Maximum number of words reached!\n");
                break;
            } else {
                strcpy(wordFrequency[wordCount].word, word);
                wordFrequency[wordCount].frequency = 1;
                wordCount++;
            }
        }
    }

    fclose(file);

    printWordFrequency(wordFrequency, wordCount);

    return 0;
}