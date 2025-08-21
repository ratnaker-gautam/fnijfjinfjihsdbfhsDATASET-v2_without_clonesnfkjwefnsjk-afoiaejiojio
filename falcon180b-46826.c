//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

// Function to count the number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of characters in a line
int count_characters(char *line) {
    int count = 0;
    while (*line!= '\0') {
        count++;
        line++;
    }
    return count;
}

// Function to count the number of lines in a file
int count_lines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to count the number of words and characters in a file
void count_file(FILE *file) {
    int line_count = 0;
    int word_count = 0;
    int character_count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;
        character_count += strlen(line);
        int word_count_in_line = count_words(line);
        word_count += word_count_in_line;
    }
    printf("Total lines: %d\n", line_count);
    printf("Total words: %d\n", word_count);
    printf("Total characters: %d\n", character_count);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    count_file(file);
    fclose(file);
    return 0;
}