//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to get the user's string input
void getUserInput(char *inputString) {
    printf("🎉 Please enter a string (up to %d characters): ", MAX_LENGTH);
    fgets(inputString, MAX_LENGTH, stdin);
    // Remove the newline character if it's there
    size_t len = strlen(inputString);
    if (len > 0 && inputString[len - 1] == '\n') {
        inputString[len - 1] = '\0';
    }
}

// Function to reverse the string
void reverseString(char *inputString, char *reversedString) {
    size_t len = strlen(inputString);
    for (size_t i = 0; i < len; i++) {
        reversedString[i] = inputString[len - i - 1];
    }
    reversedString[len] = '\0'; // Null-terminate the reversed string
}

// Function to convert the string to uppercase
void toUpperCase(char *inputString, char *upperString) {
    size_t len = strlen(inputString);
    for (size_t i = 0; i < len; i++) {
        upperString[i] = toupper(inputString[i]);
    }
    upperString[len] = '\0'; // Null-terminate the uppercase string
}

// Function to count the vowels in the string
int countVowels(char *inputString) {
    int count = 0;
    char vowels[] = "aeiouAEIOU"; // Both lowercase and uppercase vowels
    size_t len = strlen(inputString);
    
    for (size_t i = 0; i < len; i++) {
        if (strchr(vowels, inputString[i]) != NULL) {
            count++;
        }
    }
    
    return count;
}

int main() {
    char inputString[MAX_LENGTH];
    char reversedString[MAX_LENGTH];
    char upperString[MAX_LENGTH];

    // Step 1: Get user input
    getUserInput(inputString);

    // Step 2: Perform string manipulations
    reverseString(inputString, reversedString);
    toUpperCase(inputString, upperString);
    int vowelCount = countVowels(inputString);
    
    // Step 3: Display the results
    printf("\n🤗 You entered: \"%s\"\n", inputString);
    printf("🔄 Reversed: \"%s\"\n", reversedString);
    printf("🔤 Uppercase: \"%s\"\n", upperString);
    printf("🎶 Number of vowels: %d\n", vowelCount);
    
    // Bonus fun: a cheerful message
    printf("\n🌟 Thank you for using the string manipulation extravaganza! 🌟\n");
    printf("✨ Keep shining bright and stay happy! ✨\n");

    return 0;
}