//Falcon-180B DATASET v1.0 Category: Text processing ; Style: immersive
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
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i, j, k, numWords = 0;
    WordCount words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        while (isspace(line[i])) {
            i++;
        }
        j = 0;
        while (i < strlen(line) &&!isspace(line[i])) {
            word[j++] = tolower(line[i++]);
            if (j >= MAX_WORD_LENGTH) {
                break;
            }
        }
        word[j] = '\0';

        for (k = 0; k < numWords; k++) {
            if (strcmp(word, words[k].word) == 0) {
                words[k].count++;
                break;
            }
        }

        if (k == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            } else {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}