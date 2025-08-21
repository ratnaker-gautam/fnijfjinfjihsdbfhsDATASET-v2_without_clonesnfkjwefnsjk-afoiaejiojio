//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

void encrypt(char *input, char *output, int key) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] + key; // Simple Caesar Cipher
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

void decrypt(char *input, char *output, int key) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] - key; // Reverse Caesar Cipher
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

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

void toUppercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

void toLowercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

void concatenateStrings(char *dest, const char *src) {
    while (*dest) dest++; // Move to end of dest
    while ((*dest++ = *src++)); // Copy src to dest
}

int main() {
    char input[MAX_LENGTH];
    char encrypted[MAX_LENGTH];
    char decrypted[MAX_LENGTH];
    char reversed[MAX_LENGTH];
    char upper[MAX_LENGTH];
    char lower[MAX_LENGTH];
    char concatResult[MAX_LENGTH] = "";

    int key = 3; // Caesar Cipher key

    printf("Enter a string (max length %d): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    // Encrypting the input
    encrypt(input, encrypted, key);
    printf("Encrypted: %s\n", encrypted);

    // Decrypting the encrypted string
    decrypt(encrypted, decrypted, key);
    printf("Decrypted: %s\n", decrypted);

    // Reversing the input string
    strcpy(reversed, input);
    reverseString(reversed);
    printf("Reversed: %s\n", reversed);

    // Converting the input to uppercase
    strcpy(upper, input);
    toUppercase(upper);
    printf("Uppercase: %s\n", upper);

    // Converting the input to lowercase
    strcpy(lower, input);
    toLowercase(lower);
    printf("Lowercase: %s\n", lower);

    // Concatenating strings
    concatenateStrings(concatResult, input);
    concatenateStrings(concatResult, " : ");
    concatenateStrings(concatResult, encrypted);
    printf("Concatenated Result: %s\n", concatResult);

    // Length of original string
    printf("Length of original string: %zu\n", strlen(input));

    // Checking for palindrome
    char temp[MAX_LENGTH];
    strcpy(temp, input);
    reverseString(temp);
    if (strcmp(temp, input) == 0) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Counting vowels
    int vowelCount = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = tolower(input[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            vowelCount++;
        }
    }
    printf("Number of vowels: %d\n", vowelCount);

    return 0;
}