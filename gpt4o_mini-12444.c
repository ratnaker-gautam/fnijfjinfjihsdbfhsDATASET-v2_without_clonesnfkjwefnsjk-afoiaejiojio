//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum
unsigned char calculateChecksum(const char *data) {
    unsigned char checksum = 0;
    while (*data) {
        checksum ^= *data; // XOR each character
        data++;
    }
    return checksum;
}

// Color codes for cheerful output
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"

// Function to display a cheerful message
void displayCheerfulMessage() {
    printf(BLUE "===================================\n");
    printf(YELLOW "Welcome to the Cheerful Checksum Calculator!\n");
    printf(BLUE "===================================\n");
}

// Function to get input from user
void getInput(char *buffer, int size) {
    printf(GREEN "Please enter the data string (max %d characters): " RESET, size - 1);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

// Main function
int main() {
    const int BUFFER_SIZE = 256;
    char inputData[BUFFER_SIZE];

    // Display a cheerful message 
    displayCheerfulMessage();

    // Get user input
    getInput(inputData, BUFFER_SIZE);

    // Calculate checksum
    unsigned char checksum = calculateChecksum(inputData);

    // Display the results
    printf(BLUE "\nThe data you entered: " RESET "%s\n", inputData);
    printf(BLUE "The calculated checksum is: " RESET "%u\n", checksum);
    printf(GREEN "Thank you for using the Cheerful Checksum Calculator!\n");
    printf(BLUE "===================================\n" RESET);

    return 0;
}