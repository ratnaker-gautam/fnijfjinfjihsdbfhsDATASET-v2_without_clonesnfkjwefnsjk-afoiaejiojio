//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MAX_FILE_NAME_LEN 100

// Function to check if a character is a letter or a digit
int is_valid_char(char c) {
    return (isalpha(c) || isdigit(c));
}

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
    int count = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to count the number of characters in a file
int count_chars(FILE* file) {
    int count = 0;
    char c;
    while ((c = fgetc(file))!= EOF) {
        count++;
    }
    return count;
}

// Function to print the word count, line count, and character count for a file
void print_counts(char* filename, int word_count, int line_count, int char_count) {
    printf("Word count for %s: %d\n", filename, word_count);
    printf("Line count for %s: %d\n", filename, line_count);
    printf("Character count for %s: %d\n", filename, char_count);
}

// Function to read a file and count the number of words, lines, and characters
void count_file(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    int word_count = 0;
    int line_count = 0;
    int char_count = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character from line
        word_count += count_words(line);
        line_count++;
        char_count += strlen(line);
    }
    fclose(file);
    print_counts(filename, word_count, line_count, char_count);
}

// Main function
int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    count_file(argv[1]);
    return 0;
}