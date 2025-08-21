//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LENGTH 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct log_stats {
    int num_lines;
    int num_words;
    struct word_count top_words[10];
};

void read_log_file(FILE* log_file, struct log_stats* stats) {
    char line[MAX_LOG_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int line_count = 0;

    while (fgets(line, MAX_LOG_LENGTH, log_file)!= NULL) {
        line_count++;

        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        char* token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            tolower(word);

            // Increment word count
            int i;
            for (i = 0; i < word_count; i++) {
                if (strcmp(stats->top_words[i].word, word) == 0) {
                    stats->top_words[i].count++;
                    break;
                }
            }

            // Add new word to top words array
            if (i == word_count) {
                strcpy(stats->top_words[word_count].word, word);
                stats->top_words[word_count].count = 1;
                word_count++;
            }

            token = strtok(NULL, " ");
        }
    }

    stats->num_lines = line_count;
    stats->num_words = word_count;
}

void print_log_stats(struct log_stats* stats) {
    printf("Number of lines: %d\n", stats->num_lines);
    printf("Number of words: %d\n", stats->num_words);
    printf("Top 10 words:\n");

    int i;
    for (i = 0; i < stats->num_words; i++) {
        printf("%s: %d\n", stats->top_words[i].word, stats->top_words[i].count);
    }
}

int main() {
    FILE* log_file = fopen("example.log", "r");

    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    struct log_stats stats;
    read_log_file(log_file, &stats);
    fclose(log_file);

    print_log_stats(&stats);

    return 0;
}