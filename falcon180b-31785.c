//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 256

typedef struct {
    char *word;
    int count;
} WordCount;

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *log_file;
    char line[MAX_LINE_SIZE];
    WordCount word_counts[MAX_WORD_SIZE];
    int num_words = 0;
    int word_count = 0;
    int i;

    log_file = fopen("logfile.log", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORD_SIZE; i++) {
        word_counts[i].word = (char *) malloc(MAX_WORD_SIZE);
        word_counts[i].count = 0;
    }

    while (fgets(line, MAX_LINE_SIZE, log_file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (num_words >= MAX_WORD_SIZE) {
                    printf("Error: Too many unique words in log file.\n");
                    return 1;
                }
                word_counts[num_words].word = strdup(word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " ");
        }
        word_count++;
    }

    fclose(log_file);

    printf("Total words: %d\n", word_count);
    print_word_counts(word_counts, num_words);

    for (i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }

    return 0;
}