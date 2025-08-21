//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Romeo and Juliet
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
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *file = fopen("romeo_and_juliet.txt", "r");
    char line[1000];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:\"'");

        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Reached maximum number of words.\n");
                return 1;
            }

            int len = strlen(word);

            if (len > MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                return 1;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;

            numWords++;

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}