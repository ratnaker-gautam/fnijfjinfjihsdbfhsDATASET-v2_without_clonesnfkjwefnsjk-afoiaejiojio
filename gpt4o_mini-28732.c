//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_BUFFER_SIZE 1024

// A function declaration: for counting the enchanting words!
int countWordsInFile(const char *filename);

// The main event occurs here
int main() {
    char filename[MAX_FILENAME_LENGTH];

    // A warm welcome note
    printf("🌟 Welcome to the Word Count Tool! 🌟\n");
    
    // Asking the user for the magical file name
    printf("Please enter the name of the text file you wish to analyze: ");
    fgets(filename, MAX_FILENAME_LENGTH, stdin);

    // Removing the newline character that fgets may include
    filename[strcspn(filename, "\n")] = 0;

    // Counting words from the specified file
    int wordCount = countWordsInFile(filename);

    // Presenting the results like a true magician
    if (wordCount >= 0) {
        printf("🎉 The total number of enchanting words in '%s' is: %d\n", filename, wordCount);
    }

    return 0;
}

// The function that does the heavy lifting, counting words like a diligent librarian
int countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    // Oops! The file is not found. A terrible mishap indeed!
    if (!file) {
        fprintf(stderr, "🚫 Error: Could not open file '%s'. Please check the filename and try again.\n", filename);
        return -1;
    }

    int wordCount = 0;
    char buffer[MAX_BUFFER_SIZE];
    int inWord = 0;

    // Let's dive into the ocean of text and count the words!
    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; buffer[i] != '\0'; i++) {
            // Checking for alphabetic characters to recognize words
            if (isalpha(buffer[i])) {
                if (!inWord) {
                    inWord = 1;  // We are now in a word
                    wordCount++; // Increment the word count!
                }
            } else {
                inWord = 0; // We are out of the word now
            }
        }
    }

    // Close the magical book (file)
    fclose(file);

    return wordCount;  // Return the total count of words found
}