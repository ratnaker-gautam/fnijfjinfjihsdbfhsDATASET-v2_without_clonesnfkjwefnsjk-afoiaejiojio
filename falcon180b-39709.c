//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

// Function to count the number of words in a line
int count_words(char* line) {
    int count = 0;
    char* word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " \t\n\r\f\v");
    }
    return count;
}

// Function to print the word count for each line
void print_word_count(char* line, int count) {
    printf("Word count for line '%s': %d\n", line, count);
}

// Function to read the file and print the word count for each line
void read_file(FILE* fp) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        int count = count_words(line);
        print_word_count(line, count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    read_file(fp);

    fclose(fp);
    return 0;
}