//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_log_file(FILE *log_file, WordCount *word_counts, int num_words) {
    char line[MAX_LOG_SIZE];
    while (fgets(line, MAX_LOG_SIZE, log_file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words < MAX_WORD_LENGTH - 1) {
                    strcpy(word_counts[num_words].word, token);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, " ");
        }
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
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
        printf("Error opening log file.\n");
        return 1;
    }

    int num_words = 0;
    WordCount word_counts[MAX_WORD_LENGTH];

    read_log_file(log_file, word_counts, num_words);

    fclose(log_file);

    print_word_counts(word_counts, num_words);

    return 0;
}