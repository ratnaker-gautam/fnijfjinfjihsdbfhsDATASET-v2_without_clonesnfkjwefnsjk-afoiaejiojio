//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_log_file(FILE* log_file, WordCount* word_counts, int num_word_counts) {
    char line[MAX_LOG_SIZE];
    while (fgets(line, MAX_LOG_SIZE, log_file)) {
        char* token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_word_counts) {
                if (num_word_counts >= MAX_WORD_LENGTH) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(word_counts[num_word_counts].word, token);
                word_counts[num_word_counts].count = 1;
                num_word_counts++;
            }
            token = strtok(NULL, " ");
        }
    }
}

void print_word_counts(WordCount* word_counts, int num_word_counts) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    FILE* log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    WordCount word_counts[MAX_WORD_LENGTH];
    int num_word_counts = 0;

    read_log_file(log_file, word_counts, num_word_counts);

    print_word_counts(word_counts, num_word_counts);

    fclose(log_file);
    return 0;
}