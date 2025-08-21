//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function Prototypes
void reverseString(char str[]);
void convertToUpper(char str[]);
int countVowels(const char str[]);
int countConsonants(const char str[]);
void concatenateStrings(char str1[], const char str2[]);

// Main function
int main() {
    char str1[MAX_LENGTH];
    char str2[MAX_LENGTH];
    int vowels, consonants;

    printf("Enter the first string (max %d characters): ", MAX_LENGTH - 1);
    fgets(str1, MAX_LENGTH, stdin); // Read a string from the standard input
    str1[strcspn(str1, "\n")] = 0; // Remove the trailing newline character if present

    printf("Enter the second string (max %d characters): ", MAX_LENGTH - 1);
    fgets(str2, MAX_LENGTH, stdin);
    str2[strcspn(str2, "\n")] = 0;

    // Display original strings
    printf("\nOriginal Strings:\n");
    printf("String 1: %s\n", str1);
    printf("String 2: %s\n", str2);

    // Reverse the first string
    reverseString(str1);
    printf("Reversed String 1: %s\n", str1);

    // Convert the first string to uppercase
    convertToUpper(str1);
    printf("Uppercase String 1: %s\n", str1);

    // Count vowels and consonants in the first string
    vowels = countVowels(str1);
    consonants = countConsonants(str1);
    printf("In String 1, Vowels: %d, Consonants: %d\n", vowels, consonants);

    // Concatenate the two strings
    concatenateStrings(str1, str2);
    printf("Concatenated String: %s\n", str1);

    return 0;
}

// Function to reverse a string
void reverseString(char str[]) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to convert a string to uppercase
void convertToUpper(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to count the number of vowels in a string
int countVowels(const char str[]) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        char ch = tolower(str[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
    }
    return count;
}

// Function to count the number of consonants in a string
int countConsonants(const char str[]) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        char ch = tolower(str[i]);
        if (isalpha(ch) && !(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')) {
            count++;
        }
    }
    return count;
}

// Function to concatenate two strings
void concatenateStrings(char str1[], const char str2[]) {
    strncat(str1, " ", 1); // Add a space between the two strings
    strncat(str1, str2, MAX_LENGTH - strlen(str1) - 1); // Concatenate str2 to str1
}