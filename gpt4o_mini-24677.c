//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototype declarations
void reverseString(char str[]);
int countVowels(const char str[]);
void convertToUppercase(char str[]);
void printFormattedOutput(const char str[], int vowelCount);

int main() {
    char inputString[256]; // Buffer to hold the input string
    int vowelCount; // Variable to store the count of vowels

    printf("Welcome to the Ultimate String Manipulation Program!\n");
    printf("Please enter a string (max 255 characters): ");
    fgets(inputString, sizeof(inputString), stdin);
    
    // Remove the newline character if present
    inputString[strcspn(inputString, "\n")] = 0;

    // Reverse the string
    printf("\nYou entered: %s\n", inputString);
    
    // Count vowels
    vowelCount = countVowels(inputString);
    
    // Convert to uppercase
    convertToUppercase(inputString);
    
    // Print formatted output
    printFormattedOutput(inputString, vowelCount);
    
    return 0;
}

// Function to reverse the string
void reverseString(char str[]) {
    int n = strlen(str);
    char temp;
    for (int i = 0; i < n / 2; i++) {
        temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to count the number of vowels in the string
int countVowels(const char str[]) {
    int count = 0;
    const char *vowels = "AEIOUaeiou";
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (strchr(vowels, str[i]) != NULL) {
            count++;
        }
    }
    return count;
}

// Function to convert the string to uppercase
void convertToUppercase(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to print formatted output with reversed string and vowel count
void printFormattedOutput(const char str[], int vowelCount) {
    char reversedString[256];
    strcpy(reversedString, str);
    reverseString(reversedString);

    printf("\n======================== String Analysis ========================\n");
    printf("Original String: %s\n", str);
    printf("Reversed String: %s\n", reversedString);
    printf("Vowel Count: %d\n", vowelCount);
    printf("Uppercase: %s\n", str);
    printf("==============================================================\n");
    
    printf("Thank you for using the Ultimate String Manipulation Program!\n");
}