//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;

    if (word1->count > word2->count) {
        return -1;
    } else if (word1->count < word2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    char line[1000];
    WordCount words[1000];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",\t\n\r\f");
        while (word!= NULL) {
            if (numWords >= 1000) {
                printf("Error: Too many words.\n");
                exit(1);
            }

            WordCount *currentWord = &words[numWords];
            strncpy(currentWord->word, word, MAX_WORD_LENGTH - 1);
            currentWord->word[MAX_WORD_LENGTH - 1] = '\0';
            currentWord->count = 1;

            numWords++;

            word = strtok(NULL, ",\t\n\r\f");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compare);

    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}