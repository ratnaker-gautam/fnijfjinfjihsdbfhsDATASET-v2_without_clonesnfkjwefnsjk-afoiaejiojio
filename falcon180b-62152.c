//Falcon-180B DATASET v1.0 Category: Data mining ; Style: asynchronous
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

void process_line(char *line, WordCount *word_counts) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH && word[i]!= '\0'; i++) {
            word[i] = tolower(word[i]);
        }
        WordCount *count = NULL;
        bool found = false;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                count = &word_counts[i];
                found = true;
                break;
            }
        }
        if (!found) {
            if (word_counts[MAX_WORDS - 1].word[0]!= '\0') {
                printf("Error: maximum number of words reached.\n");
                exit(1);
            }
            strncpy(word_counts[MAX_WORDS - 1].word, word, MAX_WORD_LENGTH);
            count = &word_counts[MAX_WORDS - 1];
        }
        count->count++;
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH * 10];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        process_line(line, word_counts);
        num_words++;
    }

    fclose(file);

    print_word_counts(word_counts);

    return 0;
}