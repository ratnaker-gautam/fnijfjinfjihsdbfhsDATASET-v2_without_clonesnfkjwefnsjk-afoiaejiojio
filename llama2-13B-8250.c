//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORD_COUNT_MAX 10000

// Function to count the number of words in a given string
int wordCount(char *str) {
    int i, count = 0;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\t') {
            count++;
        }
    }
    return count;
}

// Function to count the number of words in a given file
int fileWordCount(char *filePath) {
    int count = 0;
    FILE *file = fopen(filePath, "r");
    char line[100];
    while (fgets(line, 100, file)) {
        count += wordCount(line);
    }
    fclose(file);
    return count;
}

int main() {
    // Test case 1: Count the number of words in a given string
    char str[] = "Hello World! How are you today?";
    printf("Number of words in string: %d\n", wordCount(str));

    // Test case 2: Count the number of words in a given file
    char filePath[] = "example.txt";
    FILE *file = fopen(filePath, "r");
    char line[100];
    int count = 0;
    while (fgets(line, 100, file)) {
        count += wordCount(line);
    }
    fclose(file);
    printf("Number of words in file: %d\n", count);

    // Test case 3: Count the number of words in a given string with special characters
    char str2[] = "Hello$World! How$are you today?";
    printf("Number of words in string with special characters: %d\n", wordCount(str2));

    return 0;
}