//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

typedef struct {
    int word_count;
    int line_count;
    int char_count;
} CountStats;

void initialize_stats(CountStats *stats) {
    stats->word_count = 0;
    stats->line_count = 0;
    stats->char_count = 0;
}

void count_words_lines_chars(FILE *file, CountStats *stats) {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, in_word;

    while (fgets(line, sizeof(line), file)) {
        stats->line_count++;
        stats->char_count += strlen(line);
        
        i = 0;
        in_word = 0;

        while (line[i] != '\0') {
            if ((line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= 'a' && line[i] <= 'z')) {
                if (!in_word) {
                    in_word = 1;
                    stats->word_count++;
                }
            } else {
                in_word = 0;
            }
            i++;
        }
    }
}

void display_stats(CountStats stats, const char *filename) {
    printf("File: %s\n", filename);
    printf("Lines: %d\n", stats.line_count);
    printf("Words: %d\n", stats.word_count);
    printf("Characters: %d\n", stats.char_count);
}

void print_usage() {
    printf("Usage: word_count [filename]\n");
    printf("Counts the number of words, lines, and characters in a file.\n");
}

int main(int argc, char *argv[]) {
    CountStats stats;
    FILE *file;
    
    if (argc != 2) {
        print_usage();
        return 1;
    }

    initialize_stats(&stats);

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    count_words_lines_chars(file, &stats);
    fclose(file);

    display_stats(stats, argv[1]);
    
    return 0;
}