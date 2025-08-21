//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            wordCount++;

            if (wordCount >= MAX_WORDS) {
                printf("Error: Too many words\n");
                return 1;
            }

            strcpy(words[wordCount].word, token);
            words[wordCount].count = 1;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, wordCount, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}