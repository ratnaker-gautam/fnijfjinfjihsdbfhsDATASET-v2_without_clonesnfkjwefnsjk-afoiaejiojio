//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000

typedef struct {
    char word[50];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *w1 = (WordFrequency *)a;
    WordFrequency *w2 = (WordFrequency *)b;

    if (w1->count > w2->count)
        return -1;
    else if (w1->count < w2->count)
        return 1;
    else
        return 0;
}

int main() {
    FILE *file;
    char line[100];
    char word[50];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while ((word[i] = tolower(line[i]))!= '\0') {
            i++;
        }
        word[i] = '\0';

        bool found = false;
        for (int j = 0; j < numWords; j++) {
            if (strcmp(words[j].word, word) == 0) {
                words[j].count++;
                found = true;
                break;
            }
        }

        if (!found) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;

            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}