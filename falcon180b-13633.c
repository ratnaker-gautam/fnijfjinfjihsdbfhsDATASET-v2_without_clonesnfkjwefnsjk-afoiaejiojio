//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

// Function to read a line from a file and return its length
int read_line(FILE* file, char* buffer) {
    int length = 0;
    char c;
    while ((c = fgetc(file))!= EOF) {
        if (length >= MAX_LINE_LENGTH - 1) {
            printf("Line too long: %s\n", buffer);
            exit(1);
        }
        buffer[length++] = c;
    }
    buffer[length] = '\0';
    return length;
}

// Function to compare two strings
int compare(const char* s1, const char* s2) {
    return strcmp(s1, s2);
}

// Function to find the longest word in a line
int find_longest_word(char* line) {
    int length = 0;
    int max_length = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        int word_length = strlen(word);
        if (word_length > max_length) {
            max_length = word_length;
        }
        length += word_length + 1;
        word = strtok(NULL, " ");
    }
    return max_length;
}

// Function to print a line with a given length
void print_line(char* line, int length) {
    printf("%-*s", length, line);
}

// Function to print a word with a given length
void print_word(char* word, int length) {
    printf("%-*s", length, word);
}

// Main function
int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    int length;
    while ((length = read_line(file, line)) > 0) {
        int max_word_length = find_longest_word(line);
        char word[MAX_WORD_LENGTH];
        char* token = strtok(line, " ");
        while (token!= NULL) {
            int word_length = strlen(token);
            if (word_length > max_word_length) {
                max_word_length = word_length;
            }
            strncpy(word, token, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0';
            print_word(word, max_word_length);
            printf(" ");
            token = strtok(NULL, " ");
        }
        printf("\n");
    }
    fclose(file);
    return 0;
}