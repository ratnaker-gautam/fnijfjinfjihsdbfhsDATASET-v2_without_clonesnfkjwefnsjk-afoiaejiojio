//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char str1[] = "Hello, world!"; // Initialize a string literal

    // String Length
    printf("String Length: %ld\n", strlen(str1)); // Use strlen() to determine the length

    // Concatenation
    char str2[] = " How are you?";
    strcat(str1, str2); // Use strcat() to append str2 to str1
    printf("Concatenated String: %s\n", str1);

    // Comparison
    char str3[] = "Hello, world!"; // Create another string literal
    int result = strcmp(str1, str3); // Use strcmp() to compare str1 and str3
    if (result == 0) {
        printf("Strings are equal\n");
    } else if (result < 0) {
        printf("str1 is less than str3\n");
    } else {
        printf("str1 is greater than str3\n");
    }

    // Copy
    char str4[20]; // Declare a destination string
    strcpy(str4, str1); // Use strcpy() to copy str1 to str4
    printf("Copied String: %s\n", str4);

    // Reversal
    char str5[20]; // Declare a destination string
    int i, len = strlen(str1);
    for (i = 0; i < len; i++) {
        str5[i] = str1[len - 1 - i]; // Reverse each character
    }
    str5[i] = '\0'; // Add null-terminator
    printf("Reversed String: %s\n", str5);

    // Palindrome Check
    char str6[] = "racecar"; // Initialize a string literal
    int is_palindrome = 1; // Assume it's a palindrome
    for (i = 0; i < len / 2; i++) {
        if (str6[i] != str6[len - 1 - i]) {
            is_palindrome = 0; // If characters don't match, it's not a palindrome
            break;
        }
    }
    if (is_palindrome) {
        printf("String is a palindrome\n");
    } else {
        printf("String is not a palindrome\n");
    }

    // Tokenization
    char str7[] = "This is a test string"; // Initialize a string literal
    char *token;
    token = strtok(str7, " "); // Get the first token
    while (token != NULL) {
        printf("Token: %s\n", token);
        token = strtok(NULL, " "); // Get the next token
    }

    // Integer to String Conversion
    int num = 12345;
    char str8[10]; // Declare a string to hold the conversion
    sprintf(str8, "%d", num); // Use sprintf() to convert the integer to a string
    printf("Integer to String: %s\n", str8);

    // Dynamic Memory Allocation
    char *str9 = (char *)malloc(20 * sizeof(char)); // Allocate memory for the string
    strcpy(str9, "Dynamically allocated string"); // Copy a string to the allocated memory
    printf("Dynamically Allocated String: %s\n", str9);
    free(str9); // Free the allocated memory when done

    // String Manipulation Quiz
    char str10[] = "Can you guess what this string is about?";
    printf("Guess what the string is about: ");
    char guess[100];
    gets(guess); // Get user input
    if (strstr(str10, guess) != NULL) {
        printf("Correct guess!\n");
    } else {
        printf("Incorrect guess. The string is about string manipulation.\n");
    }

    return 0;
}