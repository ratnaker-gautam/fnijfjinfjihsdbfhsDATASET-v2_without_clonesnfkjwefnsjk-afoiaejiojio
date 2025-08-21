//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORD 64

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

// Function to print a line with word count
void print_line(char* line, int count) {
    printf("%d: %s\n", count, line);
}

// Function to read a file and print each line with word count
void read_file(FILE* file) {
    char line[MAX_LINE];
    while (fgets(line, MAX_LINE, file)!= NULL) {
        int count = count_words(line);
        print_line(line, count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(2);
    }

    read_file(file);

    fclose(file);
    return 0;
}