//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(char *word, WordCount *word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (i == MAX_WORDS) {
        printf("Error: Too many unique words.\n");
        exit(1);
    }
    strcpy(word_counts[i].word, word);
    word_counts[i].count = 1;
}

int main() {
    FILE *file;
    char buffer[1024];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int i, j;

    for (i = 0; i < MAX_WORDS; i++) {
        word_counts[i].word[0] = '\0';
        word_counts[i].count = 0;
    }

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open input file.\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        word = strtok(buffer, ",.!?;:\"'`[]{}()<>");
        while (word!= NULL) {
            for (j = 0; j < strlen(word); j++) {
                if (!isalpha(word[j])) {
                    word[j] = '\0';
                }
            }
            add_word(word, word_counts);
            word = strtok(NULL, ",.!?;:\"'`[]{}()<>");
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}