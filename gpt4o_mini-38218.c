//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_FILE_NAME 100

// Function to count words in a given string
int countWords(const char *str) {
    int count = 0;
    int inWord = 0; // Flag to indicate if we're inside a word

    while (*str) {
        if (isspace(*str)) {
            inWord = 0; // We hit a space, not in a word
        } else if (inWord == 0) {
            inWord = 1; // We found a new word
            count++; // Increment word count
        }
        str++;
    }
    return count;
}

// Function to read file and count words
void countWordsInFile(const char *fileName) {
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Oops! Unable to open file '%s'. Please make sure it exists!\n", fileName);
        return;
    }

    char line[MAX_WORD_LENGTH];
    int totalWords = 0;

    printf("Yay! I will count the words in the file '%s'. Let's get started!\n", fileName);
    
    // Read through each line of the file
    while (fgets(line, sizeof(line), file)) {
        totalWords += countWords(line);
    }
    
    printf("Great job! We found a total of %d words in the file '%s'.\n", totalWords, fileName);
    fclose(file);
}

int main() {
    char fileName[MAX_FILE_NAME];

    printf("🎉 Welcome to the Happy Word Count Tool! 🎉\n");
    printf("Please enter the name of the file you'd like to analyze (including '.txt'): ");
    scanf("%99s", fileName); // Get file name from user, limit to 99 chars

    countWordsInFile(fileName);

    printf("Thank you for using the Happy Word Count Tool! Have a wonderful day! 🌈\n");
    return 0;
}