//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    int word_count;
    int line_count;
    int char_count;
} Stats;

Stats count_words_in_file(const char *filename);
void process_line(const char *line, Stats *stats);
int is_word_char(char c);
void print_stats(const Stats *stats);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Stats stats = count_words_in_file(argv[1]);
    print_stats(&stats);

    return EXIT_SUCCESS;
}

Stats count_words_in_file(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Stats stats = {0, 0, 0};

    file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        stats.line_count++;
        process_line(line, &stats);
    }

    fclose(file);
    return stats;
}

void process_line(const char *line, Stats *stats) {
    int in_word = 0;
    stats->char_count += strlen(line);

    for (int i = 0; line[i] != '\0'; i++) {
        if (is_word_char(line[i])) {
            if (!in_word) {
                in_word = 1;
                stats->word_count++;
            }
        } else {
            in_word = 0;
        }
    }
}

int is_word_char(char c) {
    return isalpha(c) || isdigit(c) || c == '\'' || c == '-';
}

void print_stats(const Stats *stats) {
    printf("== Word Count Result ==\n");
    printf("Words: %d\n", stats->word_count);
    printf("Lines: %d\n", stats->line_count);
    printf("Characters: %d\n", stats->char_count);
    printf("=======================\n");
}