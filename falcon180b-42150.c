//Falcon-180B DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 50

// Function to count the number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, ",.?!;:");

    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }

    return count;
}

// Function to count the number of lines in a file
int count_lines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_SIZE];

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        count++;
    }

    return count;
}

// Function to count the number of characters in a file
long count_chars(FILE *file) {
    long count = 0;
    char line[MAX_LINE_SIZE];

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        count += strlen(line);
    }

    return count;
}

// Function to print the statistics of a file
void print_stats(char *filename) {
    FILE *file;
    int num_lines = 0;
    int num_words = 0;
    long num_chars = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    num_lines = count_lines(file);
    num_words = count_words(fgets(filename, MAX_LINE_SIZE, file));
    num_chars = count_chars(file);

    printf("Filename: %s\n", filename);
    printf("Number of lines: %d\n", num_lines);
    printf("Number of words: %d\n", num_words);
    printf("Number of characters: %ld\n", num_chars);

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    print_stats(argv[1]);

    return 0;
}