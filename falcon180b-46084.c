//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count characters in a string
int countChars(char* str) {
    int count = 0;
    while (*str!= '\0') {
        count++;
        str++;
    }
    return count;
}

// Function to count lines in a string
int countLines(char* str) {
    int count = 0;
    char* line = strtok(str, "\n");
    while (line!= NULL) {
        count++;
        line = strtok(NULL, "\n");
    }
    return count;
}

int main() {
    char* input = NULL;
    size_t len = 0;
    ssize_t read;

    // Read input file
    FILE* fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        return 1;
    }

    // Allocate memory for input string
    input = malloc(1024);
    if (input == NULL) {
        printf("Error: Cannot allocate memory.\n");
        fclose(fp);
        return 1;
    }

    // Read input file into string
    while ((read = getline(&input, &len, fp))!= -1) {
        if (len == 0) {
            printf("Error: Empty string.\n");
            fclose(fp);
            free(input);
            return 1;
        }
        input[read - 1] = '\0';
    }
    fclose(fp);

    // Count words, characters, and lines
    int wordCount = countWords(input);
    int charCount = countChars(input);
    int lineCount = countLines(input);

    // Print results
    printf("Word count: %d\n", wordCount);
    printf("Character count: %d\n", charCount);
    printf("Line count: %d\n", lineCount);

    // Free memory
    free(input);
    return 0;
}