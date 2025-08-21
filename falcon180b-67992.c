//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;

    return strcmp(word1->word, word2->word);
}

int main(int argc, char **argv) {
    FILE *file;
    char line[1024];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words in file.\n");
                fclose(file);
                return 1;
            }

            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }

            strncpy(words[numWords].word, word, len);
            words[numWords].word[len] = '\0';
            words[numWords].count = 1;

            numWords++;

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}