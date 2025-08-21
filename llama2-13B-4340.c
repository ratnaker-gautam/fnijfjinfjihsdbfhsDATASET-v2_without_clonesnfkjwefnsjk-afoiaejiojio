//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 10000
#define MAX_LINE_LENGTH 256

// Function to read a line from a file and return its length
int getLineLength(FILE *file) {
    int len = 0;
    char buff[MAX_LINE_LENGTH];

    while (fgets(buff, MAX_LINE_LENGTH, file) != NULL) {
        len += strlen(buff);
    }

    return len;
}

// Function to read a file and return a list of words
void getWords(const char *filename, char ***words) {
    FILE *file = fopen(filename, "r");
    int lineCount = 0;
    int totalLen = 0;

    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    // Calculate the total length of all lines in the file
    while (getLineLength(file) > 0) {
        lineCount++;
        totalLen += getLineLength(file);
    }

    // Allocate memory for the list of words
    *words = calloc(lineCount, sizeof(char *));

    // Read each line from the file and add it to the list of words
    rewind(file);
    for (int i = 0; i < lineCount; i++) {
        char *word = malloc(MAX_LINE_LENGTH);
        fgets(word, MAX_LINE_LENGTH, file);
        word[strcspn(word, "\n")] = '\0'; // Remove the newline character
        (*words)[i] = word;
        totalLen += strlen(word);
    }

    fclose(file);
}

// Function to write a list of words to a file
void writeWords(const char *filename, char **words) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    for (int i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        fprintf(file, "%s\n", words[i]);
    }

    fclose(file);
}

int main() {
    char *words[5];
    getWords("words.txt", words); // Load the list of words from the file

    // Print the list of words
    for (int i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        printf("%d. %s\n", i + 1, words[i]);
    }

    // Add some new words to the list
    words[2] = "intelligent";
    words[4] = "coding";

    // Write the updated list of words to a new file
    writeWords("new_words.txt", words);

    return 0;
}