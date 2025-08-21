//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256

void read_lines(char lines[][MAX_LENGTH], int *line_count) {
    printf("Enter text (end with EOF, Ctrl+D):\n");
    while (*line_count < MAX_LINES && fgets(lines[*line_count], MAX_LENGTH, stdin)) {
        // Remove newline character from the end of the line
        lines[*line_count][strcspn(lines[*line_count], "\n")] = '\0';
        (*line_count)++;
    }
}

void print_lines(char lines[][MAX_LENGTH], int line_count) {
    printf("\nYou've provided the following lines:\n");
    for (int i = 0; i < line_count; i++) {
        printf("%d: %s\n", i + 1, lines[i]);
    }
}

void to_uppercase(char lines[][MAX_LENGTH], int line_count) {
    for (int i = 0; i < line_count; i++) {
        for (int j = 0; lines[i][j] != '\0'; j++) {
            if (lines[i][j] >= 'a' && lines[i][j] <= 'z') {
                lines[i][j] = lines[i][j] - ('a' - 'A');
            }
        }
    }
}

void to_lowercase(char lines[][MAX_LENGTH], int line_count) {
    for (int i = 0; i < line_count; i++) {
        for (int j = 0; lines[i][j] != '\0'; j++) {
            if (lines[i][j] >= 'A' && lines[i][j] <= 'Z') {
                lines[i][j] = lines[i][j] + ('a' - 'A');
            }
        }
    }
}

void reverse_lines(char lines[][MAX_LENGTH], int line_count) {
    for (int i = 0; i < line_count; i++) {
        int len = strlen(lines[i]);
        for (int j = 0; j < len / 2; j++) {
            char temp = lines[i][j];
            lines[i][j] = lines[i][len - j - 1];
            lines[i][len - j - 1] = temp;
        }
    }
}

void count_words(char lines[][MAX_LENGTH], int line_count) {
    int total_words = 0;
    for (int i = 0; i < line_count; i++) {
        char *token = strtok(lines[i], " ");
        while (token != NULL) {
            total_words++;
            token = strtok(NULL, " ");
        }
    }
    printf("Total number of words: %d\n", total_words);
}

int main() {
    char lines[MAX_LINES][MAX_LENGTH];
    int line_count = 0;
    
    read_lines(lines, &line_count);
    
    print_lines(lines, line_count);
    
    to_uppercase(lines, line_count);
    printf("\nLines in uppercase:\n");
    print_lines(lines, line_count);
    
    to_lowercase(lines, line_count);
    printf("\nLines in lowercase:\n");
    print_lines(lines, line_count);
    
    reverse_lines(lines, line_count);
    printf("\nReversed lines:\n");
    print_lines(lines, line_count);
    
    count_words(lines, line_count);
    
    return 0;
}