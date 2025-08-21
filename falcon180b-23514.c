//Falcon-180B DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000 // Maximum length of each line
#define MAX_NUM_LINES 10000 // Maximum number of lines

// Structure to hold each line of text
typedef struct {
    char text[MAX_LINE_LENGTH]; // The actual text
    int length; // The length of the text (excluding the null terminator)
} Line;

// Function to read in a line of text from the user
void readLine(Line* line) {
    printf("Enter a line of text (maximum length %d characters):\n", MAX_LINE_LENGTH - 1);
    fgets(line->text, MAX_LINE_LENGTH, stdin); // Read in the line of text
    line->length = strlen(line->text) - 1; // Calculate the length (excluding the null terminator)
}

// Function to print out a line of text
void printLine(Line line) {
    printf("%s\n", line.text);
}

// Function to reverse the order of the lines in the array
void reverseLines(Line* lines, int numLines) {
    for (int i = 0; i < numLines / 2; i++) {
        Line temp = lines[i];
        lines[i] = lines[numLines - i - 1];
        lines[numLines - i - 1] = temp;
    }
}

int main() {
    int numLines;
    printf("Enter the number of lines you want to process (maximum %d):\n", MAX_NUM_LINES);
    scanf("%d", &numLines);

    Line lines[MAX_NUM_LINES];

    for (int i = 0; i < numLines; i++) {
        readLine(&lines[i]);
    }

    printf("Original lines:\n");
    for (int i = 0; i < numLines; i++) {
        printLine(lines[i]);
    }

    reverseLines(lines, numLines);

    printf("\nReversed lines:\n");
    for (int i = 0; i < numLines; i++) {
        printLine(lines[i]);
    }

    return 0;
}