//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINES 10000
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *line;
    int length;
    int count;
} line_t;

line_t lines[MAX_LINES];
int num_lines = 0;

void read_lines(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        lines[num_lines].line = strdup(line);
        lines[num_lines].length = strlen(line);
        lines[num_lines].count = 1;
        num_lines++;
    }

    fclose(fp);
}

void count_words(char *line, int *words) {
    int state = 0;
    for (int i = 0; i < strlen(line); i++) {
        if (isalpha(line[i])) {
            if (state == 0) {
                state = 1;
                (*words)++;
            }
        } else {
            state = 0;
        }
    }
}

void count_words_in_lines() {
    for (int i = 0; i < num_lines; i++) {
        int words = 0;
        count_words(lines[i].line, &words);
        lines[i].count = words;
    }
}

void print_statistics() {
    int total_words = 0;
    int total_lines = 0;
    int total_characters = 0;

    for (int i = 0; i < num_lines; i++) {
        total_words += lines[i].count;
        total_lines++;
        total_characters += lines[i].length;
    }

    printf("Total words: %d\n", total_words);
    printf("Total lines: %d\n", total_lines);
    printf("Total characters: %d\n", total_characters);

    double mean_words = (double)total_words / total_lines;
    double stddev_words = 0;
    for (int i = 0; i < num_lines; i++) {
        stddev_words += pow(lines[i].count - mean_words, 2);
    }
    stddev_words /= total_lines;
    stddev_words = sqrt(stddev_words);

    printf("Mean words per line: %.2f\n", mean_words);
    printf("Standard deviation of words per line: %.2f\n", stddev_words);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_lines(argv[1]);
    count_words_in_lines();
    print_statistics();

    for (int i = 0; i < num_lines; i++) {
        free(lines[i].line);
    }

    return 0;
}