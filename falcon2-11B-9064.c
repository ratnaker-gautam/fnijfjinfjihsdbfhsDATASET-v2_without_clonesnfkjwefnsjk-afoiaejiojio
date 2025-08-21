//Falcon2-11B DATASET v1.0 Category: File handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function to read a line from the file
char* read_line(FILE* file) {
    char line[1000];
    fgets(line, sizeof(line), file);
    return line;
}

// Function to count the number of words in a line
int count_words(char* line) {
    int word_count = 0;
    char* token = strtok(line, " ");
    while (token!= NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    return word_count;
}

// Function to count the number of lines in a file
int count_lines(FILE* file) {
    int line_count = 0;
    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        line_count++;
    }
    return line_count;
}

// Main function
int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read lines from the file
    char* line = read_line(file);
    while (line!= NULL) {
        printf("%s\n", line);
        line = read_line(file);
    }

    // Count the number of words and lines in the file
    int word_count = count_words(line);
    int line_count = count_lines(file);

    // Print the results
    printf("Number of words: %d\n", word_count);
    printf("Number of lines: %d\n", line_count);

    fclose(file);

    return 0;
}