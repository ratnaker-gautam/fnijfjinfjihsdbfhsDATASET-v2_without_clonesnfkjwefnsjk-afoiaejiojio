//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shocked
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

// Function to count the number of words in a line of text
int count_words(char *line) {
    int count = 0;
    int in_word = 0;
    for (int i = 0; i < strlen(line); i++) {
        if (isspace(line[i])) {
            if (in_word) {
                count++;
                in_word = 0;
            }
        } else {
            in_word = 1;
        }
    }
    if (in_word) {
        count++;
    }
    return count;
}

// Function to read a file and count the number of words in it
int count_file_words(FILE *file, int *word_count) {
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;
        int word_count_line = count_words(line);
        *word_count += word_count_line;
    }
    return line_count;
}

// Function to print the word count for a file
void print_file_word_count(int file_word_count, int line_count) {
    printf("Total number of words: %d\n", file_word_count);
    printf("Average number of words per line: %.2f\n", (double)file_word_count / (double)line_count);
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int word_count = 0;
    int line_count = count_file_words(file, &word_count);
    print_file_word_count(word_count, line_count);

    fclose(file);
    return 0;
}