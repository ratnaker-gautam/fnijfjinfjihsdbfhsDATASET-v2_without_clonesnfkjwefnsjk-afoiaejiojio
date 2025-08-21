//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compareWords(const void *a, const void *b) {
    struct Word *wordA = (struct Word *) a;
    struct Word *wordB = (struct Word *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1024];
    char *word;
    int wordCount = 0;
    struct Word words[MAX_WORD_COUNT];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:\"'()[]{}<>");
        while (word!= NULL) {
            if (wordCount >= MAX_WORD_COUNT) {
                printf("Maximum word count reached.\n");
                break;
            }

            strcpy(words[wordCount].word, word);
            words[wordCount].count = 1;

            wordCount++;

            word = strtok(NULL, ",.?!;:\"'()[]{}<>");
        }
    }

    fclose(file);

    qsort(words, wordCount, sizeof(struct Word), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}