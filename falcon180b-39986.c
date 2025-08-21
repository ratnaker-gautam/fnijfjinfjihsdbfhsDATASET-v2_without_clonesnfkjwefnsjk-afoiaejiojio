//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000 // maximum number of words to count
#define MAX_WORD_LENGTH 100 // maximum length of a word

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char **argv) {
    FILE *file;
    char *line = NULL;
    size_t lineSize = 0;
    int numWords = 0;
    WordCount *wordCounts = NULL;
    int i;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while ((getline(&line, &lineSize, file))!= -1) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            numWords++;
            if (numWords == MAX_WORDS) {
                printf("Reached maximum number of words: %d\n", MAX_WORDS);
                break;
            }
            WordCount *count = (WordCount *)malloc(sizeof(WordCount));
            strncpy(count->word, word, MAX_WORD_LENGTH);
            count->count = 1;
            wordCounts = (WordCount *)realloc(wordCounts, sizeof(WordCount) * (numWords + 1));
            wordCounts[numWords - 1] = *count;
            free(count);
            word = strtok(NULL, ",.?!;:");
        }
    }

    for (i = 0; i < numWords; i++) {
        wordCounts[i].word[MAX_WORD_LENGTH - 1] = '\0';
        qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    }

    printf("Word\t\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    free(line);
    fclose(file);
    free(wordCounts);

    return 0;
}