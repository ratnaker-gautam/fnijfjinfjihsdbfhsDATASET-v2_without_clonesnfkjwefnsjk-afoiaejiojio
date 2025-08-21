//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare(const void *a, const void *b) {
    Word *word_a = (Word*)a;
    Word *word_b = (Word*)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[100];
    Word words[MAX_WORDS];
    int i = 0;
    int j = 0;
    int k = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " ");

        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                return 1;
            }

            strcpy(words[i].word, token);
            words[i].count = 1;

            i++;

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    qsort(words, i, sizeof(Word), compare);

    file = fopen("output.txt", "w");

    if (file == NULL) {
        printf("Error: Could not create file.\n");
        return 1;
    }

    for (j = 0; j < i; j++) {
        if (words[j].count > 1) {
            fprintf(file, "%s: %d\n", words[j].word, words[j].count);
        }
    }

    fclose(file);

    return 0;
}