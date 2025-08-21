//Falcon-180B DATASET v1.0 Category: Text processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char **argv) {
    FILE *file;
    char *line = NULL;
    size_t len = 0;
    int wordCount = 0;
    WordCount *wordArray = NULL;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((getline(&line, &len, file))!= -1) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            wordCount++;
            if (wordCount > MAX_WORDS) {
                printf("Maximum word count exceeded.\n");
                return 1;
            }
            WordCount *newArray = realloc(wordArray, sizeof(WordCount) * wordCount);
            if (newArray == NULL) {
                printf("Error allocating memory.\n");
                return 1;
            }
            wordArray = newArray;
            wordArray[wordCount - 1].word = strdup(word);
            wordArray[wordCount - 1].count = 1;
            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(wordArray, wordCount, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }

    free(line);
    fclose(file);
    free(wordArray);

    return 0;
}