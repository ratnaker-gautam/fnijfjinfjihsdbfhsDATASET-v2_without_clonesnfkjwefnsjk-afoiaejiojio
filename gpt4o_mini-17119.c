//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1000
#define MAX_LENGTH 100

void to_uppercase(char *line) {
    for(int i = 0; line[i]; i++) {
        line[i] = toupper(line[i]);
    }
}

void count_words(char *line, int *word_count) {
    char *token = strtok(line, " \n\t");
    while(token != NULL) {
        (*word_count)++;
        token = strtok(NULL, " \n\t");
    }
}

void reverse_string(char *line, char *reversed) {
    int length = strlen(line);
    for(int i = 0; i < length; i++) {
        reversed[i] = line[length - 1 - i];
    }
    reversed[length] = '\0';
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char lines[MAX_LINES][MAX_LENGTH];
    int line_count = 0;

    while(fgets(lines[line_count], MAX_LENGTH, file) && line_count < MAX_LINES) {
        line_count++;
    }
    fclose(file);

    // Process each line
    for(int i = 0; i < line_count; i++) {
        // Counting words
        int word_count = 0;
        count_words(lines[i], &word_count);
        
        // Print original line
        printf("Original Line %d: %s", i + 1, lines[i]);
        printf("Word Count: %d\n", word_count);

        // Convert to uppercase
        char uppercase[MAX_LENGTH];
        strcpy(uppercase, lines[i]);
        to_uppercase(uppercase);
        printf("Uppercase Line %d: %s", i + 1, uppercase);

        // Reverse the line
        char reversed[MAX_LENGTH];
        reverse_string(lines[i], reversed);
        printf("Reversed Line %d: %s", i + 1, reversed);
        
        // Add a separator for clarity
        printf("------\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    process_file(argv[1]);

    return 0;
}