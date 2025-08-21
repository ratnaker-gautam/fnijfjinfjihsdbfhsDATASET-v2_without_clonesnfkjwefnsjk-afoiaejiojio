//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1024];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.!?;:");

        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words. Exiting.\n");
                exit(1);
            }

            int len = strlen(word);

            if (len > MAX_WORD_LEN) {
                printf("Word too long. Skipping.\n");
                continue;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;

            numWords++;

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}