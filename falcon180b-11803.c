//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

// Function to count the number of words in a line
int countWords(char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of lines in a file
int countLines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to print the frequency of each word in the file
void printFrequencies(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    
    int lineCount = countLines(file);
    int wordCount = 0;
    char line[MAX_LINE_SIZE];
    char *word;
    int frequencies[26] = {0}; // assuming only lowercase letters
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        wordCount += countWords(line);
        word = strtok(line, " ");
        while (word!= NULL) {
            if (isalpha(word[0])) {
                frequencies[(int) tolower(word[0]) - 97]++;
            }
            word = strtok(NULL, " ");
        }
    }
    
    printf("Total words: %d\n", wordCount);
    printf("Frequency of each letter:\n");
    for (int i = 0; i < 26; i++) {
        printf("%c: %d\n", (char) (i + 97), frequencies[i]);
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }
    
    printFrequencies(argv[1]);
    
    return 0;
}