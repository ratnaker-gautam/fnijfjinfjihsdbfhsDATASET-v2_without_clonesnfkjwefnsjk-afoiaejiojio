//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_SIZE 1000000

// Function to count words in a file
int count_words(FILE *file) {
    int num_words = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_words += count_words_in_line(line);
    }

    return num_words;
}

// Function to count words in a line
int count_words_in_line(char *line) {
    int num_words = 0;
    char *word = strtok(line, " ");

    while (word!= NULL) {
        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Error: Word too long\n");
            exit(1);
        }
        num_words++;
        word = strtok(NULL, " ");
    }

    return num_words;
}

// Function to print help message
void print_help() {
    printf("Usage: wordcount <filename>\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        print_help();
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    int num_words = count_words(file);
    printf("The file contains %d words.\n", num_words);

    fclose(file);
    return 0;
}