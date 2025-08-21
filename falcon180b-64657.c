//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void read_log_file(FILE *log_file, WordCount *word_counts, int num_words) {
    char line[MAX_LOG_SIZE];
    while (fgets(line, MAX_LOG_SIZE, log_file)!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            char *word = strtok(line, " ");
            while (word!= NULL) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                }
                word = strtok(NULL, " ");
            }
        }
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *log_file;
    log_file = fopen("logfile.txt", "r");

    if (log_file == NULL) {
        printf("Could not open log file.\n");
        exit(1);
    }

    WordCount word_counts[3];
    strcpy(word_counts[0].word, "error");
    strcpy(word_counts[1].word, "warning");
    strcpy(word_counts[2].word, "info");

    read_log_file(log_file, word_counts, 3);

    fclose(log_file);

    print_word_counts(word_counts, 3);

    return 0;
}