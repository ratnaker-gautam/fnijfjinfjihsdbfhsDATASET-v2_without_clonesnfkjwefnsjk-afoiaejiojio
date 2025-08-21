//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function Declarations
void getInputString(char *str, int size);
void reverseString(char *str);
void toUpperCase(char *str);
void toLowerCase(char *str);
void printString(const char *str);
void processString(char *str);

// Constants
#define MAX_STRING_LENGTH 100

int main() {
    char inputString[MAX_STRING_LENGTH];

    printf("Welcome to the String Manipulation Program!\n");
    
    // Get string input from the user
    getInputString(inputString, MAX_STRING_LENGTH);
    
    // Process the string
    processString(inputString);
    
    return 0;
}

// Function to get user input
void getInputString(char *str, int size) {
    printf("Enter a string (max %d characters): ", size - 1);
    fgets(str, size, stdin);
    
    // Removing newline character if present
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Function to reverse the string
void reverseString(char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Function to convert string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (str[i] >= 'a' && str[i] <= 'z') ? str[i] - 'a' + 'A' : str[i];
    }
}

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (str[i] >= 'A' && str[i] <= 'Z') ? str[i] - 'A' + 'a' : str[i];
    }
}

// Function to print the string
void printString(const char *str) {
    printf("%s\n", str);
}

// Function to process the string with various manipulations
void processString(char *str) {
    printf("\nOriginal string: ");
    printString(str);
    
    // Reversing the string
    reverseString(str);
    printf("Reversed string: ");
    printString(str);
    
    // Converting to uppercase
    toUpperCase(str);
    printf("Uppercase string: ");
    printString(str);
    
    // Converting to lowercase
    toLowerCase(str);
    printf("Lowercase string: ");
    printString(str);
    
    // Display length of the original string
    printf("Length of the original string: %lu\n", strlen(str));
    
    // Displaying specific characters
    if (strlen(str) > 0) {
        printf("First character: '%c'\n", str[0]);
        printf("Last character: '%c'\n", str[strlen(str) - 1]);
    }
}