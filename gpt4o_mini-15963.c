//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SIZE 1024

// Function to analyze the text
void analyzeText(const char *text, int *lines, int *words, int *characters) {
    int inWord = 0; // a flag to indicate if we are in a word
    *lines = *words = *characters = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        (*characters)++; // Increment character count

        if (text[i] == '\n') {
            (*lines)++; // Increment line count
        }

        if (isspace(text[i])) {
            if (inWord) {
                inWord = 0; // we have reached the end of a word
            }
        } else {
            if (!inWord) {
                inWord = 1; // we have found the start of a word
                (*words)++; // Increment word count
            }
        }
    }

    // If the last character is not a newline, add one line
    if (text[0] != '\0') {
        (*lines)++; // Ensure we count the last line
    }
}

// Function to read text from the user
void readText(char *buffer) {
    printf("🎉 Welcome to the C Word Count Tool! 🎉\n");
    printf("Please enter your text. End with a single line with 'END':\n");

    char temp[MAX_SIZE];

    while (1) {
        fgets(temp, sizeof(temp), stdin); // Read input
        if (strcmp(temp, "END\n") == 0) { // Check for end condition
            break; // Stop taking input
        }
        strcat(buffer, temp); // Concatenate the input to the buffer
    }

    // Remove trailing new line
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Main function
int main() {
    char inputText[MAX_SIZE * 10] = ""; // Buffer to hold the text
    int lines = 0, words = 0, characters = 0;

    readText(inputText); // Read user input
    analyzeText(inputText, &lines, &words, &characters); // Analyze the text

    // Display the results in an exciting way
    printf("\n🎈🎈🎈 Word Count Results 🎈🎈🎈\n");
    printf("📖 Total Lines: %d\n", lines);
    printf("💬 Total Words: %d\n", words);
    printf("🔠 Total Characters: %d\n", characters);
    printf("🎉 Thank you for using the Word Count Tool! 🎉\n");
    
    return 0; // End the program
}