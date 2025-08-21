//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256

// Error handling with custom messages
enum ErrorCode {
    SUCCESS = 0,
    NULL_POINTER,
    FILE_NOT_FOUND,
    MEMORY_ALLOCATION_FAILURE,
    INVALID_INPUT
};

char* getErrorMessage(enum ErrorCode code) {
    switch (code) {
        case SUCCESS: 
            return "Operation completed successfully.";
        case NULL_POINTER: 
            return "Error: Attempted to dereference a NULL pointer.";
        case FILE_NOT_FOUND: 
            return "Error: The specified file could not be found.";
        case MEMORY_ALLOCATION_FAILURE: 
            return "Error: Memory allocation failed.";
        case INVALID_INPUT: 
            return "Error: The input provided is invalid.";
        default:
            return "Error: Unknown error code.";
    }
}

// Simulated file reading function
enum ErrorCode readFile(const char *fileName, char **content) {
    if (!fileName) {
        return NULL_POINTER;
    }

    FILE *file = fopen(fileName, "r");
    if (!file) {
        return FILE_NOT_FOUND;
    }

    *content = (char *)malloc(MAX_INPUT_LENGTH);
    if (!*content) {
        fclose(file);
        return MEMORY_ALLOCATION_FAILURE;
    }

    if (fgets(*content, MAX_INPUT_LENGTH, file) == NULL) {
        free(*content);
        fclose(file);
        return INVALID_INPUT;
    }

    fclose(file);
    return SUCCESS;
}

// Interactive input function
enum ErrorCode getUserInput(char **input) {
    if (!input) {
        return NULL_POINTER;
    }

    printf("Please enter some text: ");
    *input = (char *)malloc(MAX_INPUT_LENGTH);
    if (!*input) {
        return MEMORY_ALLOCATION_FAILURE;
    }

    if (fgets(*input, MAX_INPUT_LENGTH, stdin) == NULL) {
        free(*input);
        return INVALID_INPUT;
    }

    return SUCCESS;
}

// Main function where magic happens
int main() {
    char *userInput = NULL;
    char *fileContent = NULL;

    // Getting user input
    enum ErrorCode status = getUserInput(&userInput);
    if (status != SUCCESS) {
        fprintf(stderr, "%s\n", getErrorMessage(status));
        return status;
    }

    // Display what the user entered
    printf("You entered: %s", userInput);

    // Writing user input into a file
    const char *fileName = "user_input.txt";
    FILE *outputFile = fopen(fileName, "w");
    if (!outputFile) {
        fprintf(stderr, "%s\n", getErrorMessage(FILE_NOT_FOUND));
        free(userInput);
        return FILE_NOT_FOUND;
    }
    fprintf(outputFile, "%s", userInput);
    fclose(outputFile);

    // Reading the file back
    status = readFile(fileName, &fileContent);
    if (status != SUCCESS) {
        fprintf(stderr, "%s\n", getErrorMessage(status));
        free(userInput);
        return status;
    }

    // Displaying the file content
    printf("Content read from file: %s\n", fileContent);

    // Clean up
    free(userInput);
    free(fileContent);

    // Ending on a successful note
    printf("All operations completed successfully!\n");
    return SUCCESS;
}