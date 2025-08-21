//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 100

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

void init_word_counts(WordCount *word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
        strcpy(word_counts[i].word, "");
    }
}

void update_word_count(WordCount *word_counts, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            break;
        }
    }
}

void print_word_counts(WordCount *word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[WORD_LENGTH];
    WordCount word_counts[MAX_WORDS];
    init_word_counts(word_counts);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, WORD_LENGTH, file)!= NULL) {
        char *word;
        char *token = strtok(line, " ");
        while (token!= NULL) {
            word = token;
            if (isalpha(word[0])) {
                update_word_count(word_counts, word);
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);
    print_word_counts(word_counts);

    return 0;
}