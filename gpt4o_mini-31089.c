//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_WORD_LENGTH 50
#define DEFAULT_FILE "sample.txt"

void usage() {
    printf("Usage:\n");
    printf("  wordcount [filename]\n");
    printf("If no filename is given, it will default to '%s'.\n", DEFAULT_FILE);
}

void count_words(FILE *file, int *word_count, int *line_count) {
    char buffer[MAX_BUFFER];
    char *token;
    int inside_word = 0;
    
    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        (*line_count)++;
        
        token = strtok(buffer, " \n\t\r");
        while (token != NULL) {
            if (strlen(token) > 0) {
                (*word_count)++;
            }
            token = strtok(NULL, " \n\t\r");
        }
    }
}

void print_results(int word_count, int line_count, const char *filename) {
    printf("Word Count: %d\n", word_count);
    printf("Line Count: %d\n", line_count);
    printf("File: %s\n", filename);
}

void reset_counts(int *word_count, int *line_count) {
    *word_count = 0;
    *line_count = 0;
}

int main(int argc, char *argv[]) {
    FILE *file;
    int word_count = 0, line_count = 0;
    
    if (argc > 2) {
        usage();
        return 1;
    }

    char *filename = (argc == 2) ? argv[1] : DEFAULT_FILE;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    count_words(file, &word_count, &line_count);
    fclose(file);
    
    print_results(word_count, line_count, filename);

    return 0;
}