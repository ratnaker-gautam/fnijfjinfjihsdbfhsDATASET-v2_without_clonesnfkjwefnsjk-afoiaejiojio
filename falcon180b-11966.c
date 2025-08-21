//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

// Function to count the number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " \t\n\r\f\v");
    }
    return count;
}

// Function to print the word count for each line
void print_word_count(FILE *file, int *word_count) {
    char line[MAX_LINE_LEN];
    int count = 0;
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        count += count_words(line);
        (*word_count)++;
    }
    printf("Total words: %d\n", count);
}

// Function to open the file and check for errors
FILE *open_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }
    return file;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int word_count = 0;
    FILE *file = open_file(argv[1]);
    print_word_count(file, &word_count);
    fclose(file);

    return 0;
}