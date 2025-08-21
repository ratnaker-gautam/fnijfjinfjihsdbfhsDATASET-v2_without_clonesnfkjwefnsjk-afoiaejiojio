//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 100
#define MAX_WORD_SIZE 20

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

// Function to read a line from the file and store it in a buffer
void readLine(FILE *fp, char *buffer) {
    fgets(buffer, MAX_LINE_SIZE, fp);
    buffer[strcspn(buffer, "\n")] = '\0';
}

// Function to read a word from the buffer and store it in a string
void readWord(char *buffer, char *word) {
    strncpy(word, buffer, MAX_WORD_SIZE);
    word[MAX_WORD_SIZE - 1] = '\0';
}

// Function to print the word count for a line
void printWordCount(char *line, int count) {
    printf("Word count for line: %s\n", line);
    printf("Number of words: %d\n", count);
}

int main() {
    // Open the file for reading
    FILE *fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read each line in the file and count the number of words
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        int count = countWords(line);
        printf("Line: %s\n", line);
        printWordCount(line, count);
        printf("\n");
    }

    // Close the file
    fclose(fp);

    return 0;
}