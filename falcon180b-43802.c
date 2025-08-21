//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        word_counts[i].count = 0;
    }
}

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void count_words(char *line, WordCount *word_counts) {
    char delimiters[] = " \t\r\n";
    char *token;
    char *word = strtok_r(line, delimiters, &token);

    while (word!= NULL) {
        int word_length = strlen(word);
        if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
            word_counts[word_length - 1].count++;
        }
        word = strtok_r(NULL, delimiters, &token);
    }
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].count > 0) {
            printf("%d-%d characters: %d\n", i + 1, i + 1, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_LENGTH];

    initialize_word_counts(word_counts);

    if ((file = fopen("logfile.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count_words(line, word_counts);
    }

    fclose(file);

    qsort(word_counts, MAX_WORD_LENGTH, sizeof(WordCount), compare_strings);

    printf("Word counts:\n");
    print_word_counts(word_counts);

    return 0;
}