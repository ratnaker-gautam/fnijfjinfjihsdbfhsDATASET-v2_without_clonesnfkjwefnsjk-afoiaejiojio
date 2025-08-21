//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NUMBER_OF_LINES 1000

void processText(char *inputText[], int lineCount);
void printShockedOutput(char *outputText[], int outputCount);
void cleanupMemory(char *text[], int lineCount);

int main() {
    char *textLines[MAX_NUMBER_OF_LINES]; // To store pointers of each line
    char buffer[MAX_LINE_LENGTH]; // Buffer to hold lines while reading
    int lineCount = 0;

    printf("Welcome to the SHOCKED Text Processing Program!\n");
    printf("You can input up to %d lines of text. End with 'exit'.\n", MAX_NUMBER_OF_LINES);
    
    // Read lines input by user
    while (lineCount < MAX_NUMBER_OF_LINES) {
        printf("Enter line %d (or type 'exit' to finish): ", lineCount + 1);
        fgets(buffer, MAX_LINE_LENGTH, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character

        // Check for exit condition
        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Allocate memory for the input line
        textLines[lineCount] = (char *)malloc(strlen(buffer) + 1);
        if (textLines[lineCount] == NULL) {
            fprintf(stderr, "Memory allocation failed! Exiting...\n");
            cleanupMemory(textLines, lineCount);
            return 1;
        }

        strcpy(textLines[lineCount], buffer);
        lineCount++;
    }

    // Process the text inputted
    processText(textLines, lineCount);

    // Cleanup
    cleanupMemory(textLines, lineCount);

    return 0;
}

void processText(char *inputText[], int lineCount) {
    char *outputLines[MAX_NUMBER_OF_LINES];
    int outputCount = 0;

    printf("\nProcessing your lines... Prepare for the SHOCK!\n");

    for (int i = 0; i < lineCount; i++) {
        // Shockingly reverse the line
        int len = strlen(inputText[i]);
        outputLines[i] = (char *)malloc(len + 1);
        if (outputLines[i] == NULL) {
            fprintf(stderr, "Memory allocation failed during processing! Exiting...\n");
            cleanupMemory(outputLines, outputCount);
            return;
        }

        for (int j = 0; j < len; j++) {
            outputLines[i][j] = inputText[i][len - j - 1];
        }
        outputLines[i][len] = '\0'; // Null-terminate the reversed string
        outputCount++;
    }

    // Shockingly print the output
    printShockedOutput(outputLines, outputCount);
}

void printShockedOutput(char *outputText[], int outputCount) {
    printf("\nHere is your SHOCKING output:\n");
    for (int i = 0; i < outputCount; i++) {
        printf("Shocked Line %d: %s\n", i + 1, outputText[i]);
    }
}

void cleanupMemory(char *text[], int lineCount) {
    for (int i = 0; i < lineCount; i++) {
        free(text[i]); // Free each line of text
    }
}