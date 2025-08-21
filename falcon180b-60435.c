//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

// Function to count the number of words in a line
int count_words(char* line) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of lines in a file
int count_lines(FILE* file) {
    char line[MAX_LINE_LENGTH];
    int count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to count the number of words in a file
int count_words_in_file(char* file_name) {
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", file_name);
        return 0;
    }
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count += count_words(line);
    }
    fclose(file);
    return count;
}

// Function to print usage instructions
void print_usage() {
    printf("Usage:./word_count <filename>\n");
}

int main(int argc, char** argv) {
    if (argc < 2) {
        print_usage();
        return 1;
    }
    char* file_name = argv[1];
    int word_count = count_words_in_file(file_name);
    printf("The file %s contains %d words.\n", file_name, word_count);
    return 0;
}