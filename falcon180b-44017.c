//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

void process_line(char *line, WordCount *word_counts, int num_word_counts) {
    char *word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_word_counts; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_word_counts) {
            if (num_word_counts >= MAX_WORD_LENGTH) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strncpy(word_counts[num_word_counts].word, word, MAX_WORD_LENGTH - 1);
            word_counts[num_word_counts].word[MAX_WORD_LENGTH - 1] = '\0';
            word_counts[num_word_counts].count = 1;
            num_word_counts++;
        }
        word = strtok(NULL, " \t\n\r\f\v");
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    qsort(word_counts, num_word_counts, sizeof(WordCount), compare_words);

    printf("Word count:\n");
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    int num_word_counts = 0;
    WordCount word_counts[MAX_WORD_LENGTH];

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        process_line(line, word_counts, num_word_counts);
    }

    fclose(log_file);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}