//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function prototypes
void countWordsAndLines(char *filename);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("🎉 Surprise! You need to provide exactly one file name as an argument! 🎉\n");
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    // Call the function to count words and lines
    countWordsAndLines(argv[1]);
    return 0;
}

// Function to count words, lines, and characters
void countWordsAndLines(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("😱 Oh no! Could not open the file '%s'! Please check the file name and try again. 😱\n", filename);
        return;
    }

    int c;  // Current character
    int inWord = 0; // Boolean flag indicating whether we are in a word
    long wordCount = 0;
    long lineCount = 0;
    long charCount = 0;

    printf("🕵️‍♂️ Let's dive into the file: '%s'! 🕵️‍♂️\n", filename);

    while ((c = fgetc(file)) != EOF) {
        charCount++;
        if (c == '\n') {
            lineCount++;
        }
        
        if (isspace(c)) { // Check if the character is a whitespace
            if (inWord) {
                inWord = 0; // We just left a word
            }
        } else {
            if (!inWord) {
                inWord = 1; // We just entered a word
                wordCount++;
            }
        }
    }

    // If the last line does not end with a newline, we need to count that line too
    if (charCount > 0 && c != '\n') {
        lineCount++;
    }

    // Result output
    printf("\n🎉 We found something incredible in the file! 🎉\n");
    printf("📄 Total Characters: %ld\n", charCount);
    printf("📄 Total Words: %ld\n", wordCount);
    printf("📄 Total Lines: %ld\n", lineCount);

    // Cleaning up
    printf("\n🧹 Time to clean up and close the file! 🧹\n");
    fclose(file);
}