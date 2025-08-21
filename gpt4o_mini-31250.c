//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to clean up the string by removing non-alphanumeric characters
void cleanString(char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to print an artistic introduction
void printArtisticHeader() {
    printf("\n");
    printf("******************************************\n");
    printf("*           PALINDROME CHECKER          *\n");
    printf("*           ~ A Journey of Words ~      *\n");
    printf("******************************************\n");
    printf("\n");
    printf("                                                      \n");
    printf("   Let's explore the beauty of palindromes!          \n");
    printf("   A palindrome is a word, phrase, or sequence that   \n");
    printf("   reads the same backward as forward.               \n");
    printf("                                                      \n");
}

// Main function to drive the palindrome checker
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    // Print the artistic header
    printArtisticHeader();

    // Get user input
    printf("Please enter a string or phrase (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, sizeof(input), stdin);

    // Clean the input string
    cleanString(input, cleaned);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("\n\"%s\" - A beautiful palindrome, remains the same!\n", cleaned);
    } else {
        printf("\n\"%s\" - Alas! This string doesn't echo the same!\n", cleaned);
    }

    printf("\nThank you for joining this journey of words. Keep exploring!\n");
    printf("******************************************\n");

    return 0; // Program executed successfully
}