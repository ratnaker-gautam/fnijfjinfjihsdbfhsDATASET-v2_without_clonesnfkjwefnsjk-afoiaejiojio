//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function prototypes
void reverseString(char* str);
void toUpperCase(char* str);
void characterFrequency(char* str);
void clearInputBuffer();

int main() {
    char inputString[MAX_LENGTH];
    
    // Input string
    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(inputString, MAX_LENGTH, stdin);
    
    // Remove newline character
    inputString[strcspn(inputString, "\n")] = 0;

    // Reverse string
    reverseString(inputString);
    printf("Reversed String: %s\n", inputString);
    
    // Convert to uppercase
    toUpperCase(inputString);
    printf("Uppercase String: %s\n", inputString);
    
    // Reset the string for frequency analysis
    printf("Enter another string to check character frequency: ");
    fgets(inputString, MAX_LENGTH, stdin);
    inputString[strcspn(inputString, "\n")] = 0;

    // Character frequency
    characterFrequency(inputString);
    
    return 0;
}

// Function to reverse a string in-place
void reverseString(char* str) {
    int left = 0;
    int right = strlen(str) - 1;
    char temp;

    while (left < right) {
        temp = str[left];
        str[left] = str[right];
        str[right] = temp;
        
        left++;
        right--;
    }
}

// Function to convert a string to uppercase
void toUpperCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to count and display frequency of each character
void characterFrequency(char* str) {
    int count[256] = {0}; // Assuming ASCII

    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {
            count[(unsigned char)str[i]]++;
        }
    }

    printf("Character Frequency:\n");
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) {
            printf("'%c' - %d\n", (char)i, count[i]);
        }
    }
}

// Function to clear the input buffer (not used here but helpful for completeness)
void clearInputBuffer() {
    while(getchar() != '\n');
}