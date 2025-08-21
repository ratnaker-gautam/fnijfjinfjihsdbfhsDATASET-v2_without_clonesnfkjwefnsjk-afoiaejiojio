//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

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

// Function to print a line with words separated by underscores
void print_line(char* line) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        printf("%s_", word);
        word = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to read a file and print out the lines with underscores
void read_file(FILE* file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int word_count = count_words(line);
        printf("%d words in line:\n", word_count);
        print_line(line);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }
    read_file(file);
    fclose(file);
    return 0;
}