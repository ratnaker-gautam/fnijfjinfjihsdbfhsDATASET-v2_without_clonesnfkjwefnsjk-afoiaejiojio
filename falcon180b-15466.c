//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to count words in a string
int count_words(char *str) {
    int count = 0;
    char *word = strtok(str, " \t\n\r\f\v");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " \t\n\r\f\v");
    }
    return count;
}

// Function to read a file line by line
void read_file(FILE *file, int (*count_function)(char *)) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        (*count_function)(line);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Count words in the file
    int word_count = 0;
    read_file(file, &count_words);
    word_count = count_words("\n"); // Count the last line

    // Print the word count
    printf("Word count: %d\n", word_count);

    // Close the file
    fclose(file);
    return 0;
}