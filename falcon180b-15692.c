//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

// Struct to hold each word in the line
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

// Function to split a line into words
void splitLine(char* line, WordCount words[]) {
    int i = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        strcpy(words[i].word, word);
        words[i].count = 1;
        i++;
        word = strtok(NULL, " ");
    }
}

// Function to print the word counts
void printWordCounts(WordCount words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Function to read the database file
void readDatabase(FILE* file, WordCount words[]) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        splitLine(line, words);
    }
}

int main() {
    // Open the database file
    FILE* file = fopen("database.txt", "r");
    if (file == NULL) {
        printf("Error opening database file.\n");
        return 1;
    }

    // Initialize the word count array
    WordCount words[1000];
    memset(words, 0, sizeof(WordCount) * 1000);

    // Read the database file
    readDatabase(file, words);

    // Print the word counts
    printWordCounts(words, 1000);

    // Close the database file
    fclose(file);

    return 0;
}