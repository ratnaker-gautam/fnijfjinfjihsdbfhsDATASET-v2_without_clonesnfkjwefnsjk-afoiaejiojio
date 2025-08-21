//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int numWords = 0, i, j;
    WordFrequency words[MAX_NUM_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, 1000, file)!= NULL) {
        i = 0;
        while (line[i]!= '\n') {
            if (isalpha(line[i])) {
                strcpy(word, line + i);
                while (isalpha(line[i])) {
                    i++;
                }
                line[i] = '\0';
                i++;
            } else {
                i++;
            }
        }

        for (j = 0; j < numWords; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].frequency++;
                break;
            }
        }

        if (j == numWords) {
            if (numWords == MAX_NUM_WORDS) {
                printf("Maximum number of words reached\n");
                exit(1);
            }

            strcpy(words[numWords].word, word);
            words[numWords].frequency = 1;
            numWords++;
        }
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].frequency);
    }

    fclose(file);

    return 0;
}