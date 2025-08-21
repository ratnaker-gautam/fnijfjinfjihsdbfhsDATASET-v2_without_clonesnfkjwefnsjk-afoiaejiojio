//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME 256
#define BUFFER_SIZE 1024

typedef struct {
    int line_count;
    int word_count;
    int char_count;
} FileStats;

void initializeStats(FileStats *stats) {
    stats->line_count = 0;
    stats->word_count = 0;
    stats->char_count = 0;
}

void countWordsAndLines(FILE *file, FileStats *stats) {
    char buffer[BUFFER_SIZE];
    int in_word = 0;

    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        stats->line_count++;

        for (int i = 0; (i < strlen(buffer)); i++) {
            stats->char_count++;
            if (isspace(buffer[i])) {
                if (in_word) {
                    stats->word_count++;
                    in_word = 0;
                }
            } else {
                in_word = 1;
            }
        }
        
        // If we ended in a word, count it
        if (in_word) {
            stats->word_count++;
        }
        in_word = 0; // Reset for the next line
    }
}

void displayResults(const FileStats *stats, const char *filename) {
    printf("File: %s\n", filename);
    printf("Lines: %d\n", stats->line_count);
    printf("Words: %d\n", stats->word_count);
    printf("Characters: %d\n", stats->char_count);
}

FILE* openFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening the file");
        exit(EXIT_FAILURE);
    }
    return file;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FileStats stats;
    initializeStats(&stats);

    FILE *file = openFile(argv[1]);
    countWordsAndLines(file, &stats);
    fclose(file);

    displayResults(&stats, argv[1]);
    return EXIT_SUCCESS;
}