//Falcon-180B DATASET v1.0 Category: File handling ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size in bytes
#define MAX_LINE_SIZE 1000 // Maximum line size in characters
#define MAX_WORD_SIZE 100 // Maximum word size in characters

typedef struct {
    char *filename;
    FILE *file;
    int num_lines;
    int num_words;
    int num_chars;
} FileStats;

void count_stats(FILE *file, FileStats *stats) {
    char line[MAX_LINE_SIZE];
    int num_chars = 0;
    int num_words = 0;
    int num_lines = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_lines++;
        num_chars += strlen(line);

        char *word = strtok(line, " \t\n\r\f\v,.?!;:\"'()[]{}<>");
        while (word!= NULL) {
            num_words++;
            num_chars += strlen(word);
            word = strtok(NULL, " \t\n\r\f\v,.?!;:\"'()[]{}<>");
        }
    }

    stats->filename = (char *)malloc(strlen(file) + 1);
    strcpy(stats->filename, file);
    stats->file = file;
    stats->num_lines = num_lines;
    stats->num_words = num_words;
    stats->num_chars = num_chars;
}

void print_stats(FileStats *stats) {
    printf("Filename: %s\n", stats->filename);
    printf("Number of lines: %d\n", stats->num_lines);
    printf("Number of words: %d\n", stats->num_words);
    printf("Number of characters: %d\n", stats->num_chars);
}

void free_stats(FileStats *stats) {
    free(stats->filename);
    fclose(stats->file);
}

int main() {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char date[80];
    strftime(date, 80, "%Y-%m-%d", tm);

    char filename[80] = "stats_";
    strcat(filename, date);
    strcat(filename, ".txt");

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not create file.\n");
        return 1;
    }

    FileStats stats;
    count_stats(file, &stats);
    print_stats(&stats);

    free_stats(&stats);
    fclose(file);

    return 0;
}