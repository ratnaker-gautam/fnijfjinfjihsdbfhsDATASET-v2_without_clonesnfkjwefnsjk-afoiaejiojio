//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void reverseString(char str[]);
void convertToUpper(char str[]);
void characterFrequency(char str[]);

int main() {
    char input[MAX_LENGTH];
    
    printf("Enter a string (max 100 characters): ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the newline character from the end, if present
    input[strcspn(input, "\n")] = '\0';

    // Display the original string
    printf("\nOriginal String: %s\n", input);

    // Reverse the string
    reverseString(input);
    
    // Convert to uppercase
    convertToUpper(input);
    
    // Character frequency
    characterFrequency(input);

    return 0;
}

void reverseString(char str[]) {
    int length = strlen(str);
    char reversed[MAX_LENGTH];
    
    for (int i = 0; i < length; i++) {
        reversed[i] = str[length - 1 - i];
    }
    reversed[length] = '\0'; // Null-terminate the reversed string
    
    printf("Reversed String: %s\n", reversed);
}

void convertToUpper(char str[]) {
    char upperStr[MAX_LENGTH];
    int index = 0;

    while (str[index]) {
        upperStr[index] = toupper(str[index]);
        index++;
    }
    upperStr[index] = '\0'; // Null-terminate the upper case string

    printf("Uppercase String: %s\n", upperStr);
}

void characterFrequency(char str[]) {
    int frequency[256] = {0};

    // Calculate frequency of each character
    for (int i = 0; str[i]; i++) {
        frequency[(unsigned char)str[i]]++;
    }

    printf("Character Frequencies:\n");
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            printf("'%c' : %d\n", i, frequency[i]);
        }
    }
}