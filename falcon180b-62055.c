//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 1000000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_log_file(FILE *log_file, WordCount *word_counts, int num_word_counts) {
    char line[MAX_LOG_LINES];
    char *word;
    int i;

    while (fgets(line, MAX_LOG_LINES, log_file)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_word_counts) {
                word_counts[i].word[0] = '\0';
                strcpy(word_counts[i].word, word);
                word_counts[i].count = 1;
                i++;
                num_word_counts++;
            }
            word = strtok(NULL, " ");
        }
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *log_file;
    WordCount word_counts[10];
    int num_word_counts = 0;

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    read_log_file(log_file, word_counts, num_word_counts);
    fclose(log_file);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}