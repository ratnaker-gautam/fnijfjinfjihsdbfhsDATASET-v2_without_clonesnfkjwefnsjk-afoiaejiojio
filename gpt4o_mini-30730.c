//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

// Function to calculate the frequency of each character in a string
void calculateFrequency(const char *text, int frequency[256]) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (isprint(text[i])) {
            frequency[(unsigned char)text[i]]++;
        }
    }
}

// Function to display the frequency of characters
void displayFrequency(int frequency[256]) {
    printf("\nCharacter Frequency:\n");
    for (int i = 32; i < 127; i++) { // Displaying printable ASCII characters
        if (frequency[i] > 0) {
            printf("'%c': %d\n", i, frequency[i]);
        }
    }
}

// Function to count the total number of words in the text
int countWords(const char *text) {
    int count = 0;
    const char *p = text;
    int inWord = 0;

    while (*p) {
        if (isspace(*p)) {
            inWord = 0; // We are outside of word
        } else {
            if (!inWord) {
                inWord = 1; // We are inside a new word
                count++;
            }
        }
        p++;
    }

    return count;
}

// Function to count the total number of lines in the text
int countLines(char text[MAX_LINES][MAX_LINE_LENGTH], int lineCount) {
    return lineCount;
}

// Function to calculate the average word length in the text
double averageWordLength(const char *text) {
    int totalWords = countWords(text);
    int totalChars = strlen(text);
    return (totalWords > 0) ? (double)totalChars / totalWords : 0.0;
}

int main() {
    char text[MAX_LINES][MAX_LINE_LENGTH];
    int lineCount = 0;
    int frequency[256] = {0};

    printf("Enter text (max %d lines, type 'END' to finish):\n", MAX_LINES);

    // Read lines from user
    while (lineCount < MAX_LINES) {
        if (fgets(text[lineCount], MAX_LINE_LENGTH, stdin) == NULL) {
            break; // Break on EOF
        }
        // Stop if user inputs "END"
        if (strcmp(text[lineCount], "END\n") == 0) {
            break;
        }
        lineCount++;
    }

    // Concatenate all lines into a single string
    char fullText[MAX_LINES * MAX_LINE_LENGTH] = "";
    for (int i = 0; i < lineCount; i++) {
        strcat(fullText, text[i]);
    }

    // Calculate the character frequency
    calculateFrequency(fullText, frequency);

    // Display results
    displayFrequency(frequency);
    printf("\nTotal Words: %d\n", countWords(fullText));
    printf("Total Lines: %d\n", countLines(text, lineCount));
    printf("Average Word Length: %.2f\n", averageWordLength(fullText));

    return 0;
}