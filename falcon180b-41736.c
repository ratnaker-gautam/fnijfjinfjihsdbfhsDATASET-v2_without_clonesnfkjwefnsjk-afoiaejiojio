//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

void countWords(char *text) {
    char *word = strtok(text, ",.?!;:\"'()[]{}<>");
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words!\n");
            exit(1);
        }

        int len = strlen(word);
        if (len > MAX_WORD_LENGTH) {
            printf("Warning: Word \"%s\" truncated to %d characters.\n", word, MAX_WORD_LENGTH);
            len = MAX_WORD_LENGTH;
        }

        strcpy(words[numWords].word, word);
        words[numWords].count = 1;
        numWords++;

        word = strtok(NULL, ",.?!;:\"'()[]{}<>");
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file \"%s\"!\n", argv[1]);
        return 1;
    }

    char text[1000000];
    fread(text, sizeof(char), sizeof(text), file);
    fclose(file);

    countWords(text);

    return 0;
}