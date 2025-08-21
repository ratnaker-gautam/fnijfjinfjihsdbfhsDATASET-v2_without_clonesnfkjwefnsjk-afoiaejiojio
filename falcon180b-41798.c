//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file = fopen("input.txt", "r");
    char line[1000];
    char *word = NULL;
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (wordCount >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                exit(1);
            }

            words[wordCount].word = strdup(word);
            words[wordCount].count = 1;
            wordCount++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, wordCount, sizeof(WordCount), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}