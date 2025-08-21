//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count the number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, " \t\n");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " \t\n");
    }
    return count;
}

// Function to count the number of characters in a line
int count_chars(char *line) {
    int count = 0;
    while (*line!= '\0') {
        count++;
        line++;
    }
    return count;
}

// Function to count the number of lines in a file
int count_lines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to print the stats of a file
void print_stats(FILE *file) {
    int num_lines = count_lines(file);
    int num_words = 0;
    int num_chars = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_words += count_words(line);
        num_chars += count_chars(line);
    }
    printf("Number of lines: %d\n", num_lines);
    printf("Number of words: %d\n", num_words);
    printf("Number of characters: %d\n", num_chars);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    print_stats(file);

    fclose(file);
    return 0;
}