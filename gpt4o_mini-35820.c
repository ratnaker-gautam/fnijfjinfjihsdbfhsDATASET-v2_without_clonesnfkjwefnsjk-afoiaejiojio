//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to change vowels to uppercase
void vowelsToUpper(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || 
            str[i] == 'o' || str[i] == 'u') {
            str[i] = str[i] - 32; // Change to uppercase
        }
    }
}

// Function to count occurrences of a character
int countCharOccurrences(char *str, char ch) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] == ch) {
            count++;
        }
    }
    return count;
}

// Function to interleave two strings
void interleaveStrings(char *str1, char *str2, char *result) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int i, j = 0;

    for (i = 0; i < len1 || i < len2; i++) {
        if (i < len1) {
            result[j++] = str1[i];
        }
        if (i < len2) {
            result[j++] = str2[i];
        }
    }

    result[j] = '\0'; // Null terminate the result
}

// Function to create a unique character string from input
void uniqueCharacters(char *input, char *output) {
    int hash[256] = {0}; // To keep track of character occurrences
    int j = 0;

    for (int i = 0; input[i]; i++) {
        if (hash[(unsigned char)input[i]] == 0) {
            hash[(unsigned char)input[i]]++;
            output[j++] = input[i];
        }
    }

    output[j] = '\0'; // Null terminate the output string
}

// Function to print binary representation of a string (one character at a time)
void printBinaryRepresentation(char *str) {
    for (int i = 0; str[i]; i++) {
        printf("%c: ", str[i]);
        for (int j = 7; j >= 0; j--) {
            printf("%d", (str[i] >> j) & 1);
        }
        printf("\n");
    }
}

int main() {
    char input[256];
    char reversed[256];
    char unique[256];
    char interleaved[512];
    char sentence[] = "this is a mind-bending string manipulation program!";
    char result[256];

    // Get user input
    printf("Enter a string to manipulate: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    // Reverse the string
    strcpy(reversed, input);
    reverseString(reversed);
    printf("Reversed String: %s\n", reversed);

    // Change vowels to uppercase
    strcpy(result, input);
    vowelsToUpper(result);
    printf("Vowels to Uppercase: %s\n", result);

    // Count occurrences of 'a'
    int count = countCharOccurrences(input, 'a');
    printf("Occurrences of 'a': %d\n", count);

    // Interleave two strings
    char secondString[] = "Interleave!";
    interleaveStrings(input, secondString, interleaved);
    printf("Interleaved String: %s\n", interleaved);

    // Get unique characters
    uniqueCharacters(input, unique);
    printf("Unique Characters: %s\n", unique);

    // Print binary representation
    printf("Binary Representation of '%s':\n", sentence);
    printBinaryRepresentation(sentence);

    return 0;
}