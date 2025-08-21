//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 100
#define MAX_LINE_LENGTH 1024

// Function prototypes
void countWordsInFile(const char *filename);
void displayWordCount(int wordCount, int lineCount, const char *filename);

// The main driver function
int main() {
    char filename[MAX_FILENAME_LENGTH];
    
    printf("🎉 Welcome to the Exciting Word Count Tool! 🎉\n");
    printf("Please enter the filename (with .txt extension): ");
    fgets(filename, MAX_FILENAME_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline character
    
    countWordsInFile(filename);
    
    return 0;
}

// Function to count words in the file
void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("🚫 Error: Could not open file '%s'. Please check the filename and try again.\n", filename);
        return;
    }
    
    int wordCount = 0;
    int lineCount = 0;
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        lineCount++;
        
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            // Check if the token is a word
            if (strlen(token) > 0 && isalpha(token[0])) {
                wordCount++;
            }
            token = strtok(NULL, " \t\n");
        }
    }
    
    fclose(file);
    
    displayWordCount(wordCount, lineCount, filename);
}

// Function to display the word count summary
void displayWordCount(int wordCount, int lineCount, const char *filename) {
    printf("\n✨ Word Count Summary for '%s' ✨\n", filename);
    printf("Total lines: %d\n", lineCount);
    printf("Total words: %d\n", wordCount);
    printf("Thank you for using the Word Count Tool! 🎉\n");
}