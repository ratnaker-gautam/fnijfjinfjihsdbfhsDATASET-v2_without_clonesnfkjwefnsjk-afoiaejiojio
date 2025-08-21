//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

// This structure holds the file statistics
typedef struct {
    int total_words;
    int total_lines;
    int total_chars;
} FileStats;

// This function computes the file statistics
void compute_stats(const char *filename, FileStats *stats) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Oh no! Can't open the file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int in_word = 0;

    while (fgets(buffer, BUFFER_SIZE, file)) {
        stats->total_lines++;
        stats->total_chars += strlen(buffer);

        for (int i = 0; buffer[i] != '\0'; ++i) {
            if (isspace(buffer[i])) {
                if (in_word) {
                    stats->total_words++;
                    in_word = 0;
                }
            } else {
                in_word = 1;
            }
        }

        // If we ended at a word, count that word
        if (in_word) {
            stats->total_words++;
        }
    }

    fclose(file);
}

// This function prints the collected statistics
void print_stats(const char *filename, FileStats stats) {
    printf("📄 File: %s\n", filename);
    printf("📝 Total Lines: %d\n", stats.total_lines);
    printf("📖 Total Words: %d\n", stats.total_words);
    printf("🐍 Total Characters: %d\n", stats.total_chars);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "😱 Ooops! Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize file statistics
    FileStats stats = {0, 0, 0};

    // Compute statistics for the provided file
    compute_stats(argv[1], &stats);
    
    // Print out the statistics
    print_stats(argv[1], stats);

    return EXIT_SUCCESS;
}