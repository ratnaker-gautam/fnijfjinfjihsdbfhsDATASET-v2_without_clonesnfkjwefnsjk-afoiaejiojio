//Falcon-180B DATASET v1.0 Category: Educational ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    }

    return 0;
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, numWords = 0, maxWordLength = 0;
    WordCount words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        i = 0;
        while ((line[i]!= '\n') && (line[i]!= '\0')) {
            if (isalpha(line[i])) {
                word[i] = line[i];
                i++;
            } else {
                word[i] = '\0';
                i++;
            }
        }

        if (strlen(word) > 0) {
            for (j = 0; j < numWords; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (j == numWords) {
                if (numWords == MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }

                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}