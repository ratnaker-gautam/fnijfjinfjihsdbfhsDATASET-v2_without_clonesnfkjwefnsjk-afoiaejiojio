//Falcon2-11B DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to generate a random error message
char* generateErrorMessage(int errorCode) {
    switch (errorCode) {
        case 1:
            return "Error: Invalid input.";
        case 2:
            return "Error: Out of memory.";
        case 3:
            return "Error: File not found.";
        case 4:
            return "Error: Permission denied.";
        case 5:
            return "Error: Operation failed.";
        case 6:
            return "Error: Invalid argument.";
        case 7:
            return "Error: Input/output error.";
        case 8:
            return "Error: Address already in use.";
        case 9:
            return "Error: Connection refused.";
        default:
            return "Error: Unknown error.";
    }
}

// Function to print an error message
void printErrorMessage(char* errorMessage) {
    printf("Error: %s\n", errorMessage);
}

// Function to handle errors
void handleError(int errorCode) {
    char* errorMessage = generateErrorMessage(errorCode);
    printErrorMessage(errorMessage);
    exit(errorCode);
}

int main() {
    int choice;
    printf("Welcome to the Retro Error Handling Program!\n");
    printf("Please choose an option:\n");
    printf("1. Generate a random error message\n");
    printf("2. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            int errorCode = rand() % 10;
            handleError(errorCode);
            break;
        case 2:
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}