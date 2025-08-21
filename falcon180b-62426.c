//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a string is a palindrome
bool is_palindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len/2; i++) {
        if (str[i]!= str[len-i-1]) {
            return false;
        }
    }
    return true;
}

// Function to reverse a string
void reverse_string(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len/2; i++) {
        char temp = str[i];
        str[i] = str[len-i-1];
        str[len-i-1] = temp;
    }
}

// Function to translate a string into alien language
void translate_to_alien(const char* input_str, char* output_str) {
    int len = strlen(input_str);
    for (int i = 0; i < len; i++) {
        if (isalpha(input_str[i])) {
            char ascii_code = input_str[i] + 13;
            if (isupper(input_str[i])) {
                ascii_code -= 32;
            }
            output_str[i] = ascii_code;
        } else {
            output_str[i] = input_str[i];
        }
    }
}

// Function to check if a string is a palindrome in alien language
bool is_palindrome_alien(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len/2; i++) {
        if (str[i]!= str[len-i-1]) {
            return false;
        }
    }
    return true;
}

int main() {
    char input_str[1000];
    char output_str[1000];
    char reversed_str[1000];

    // Get input string from user
    printf("Enter a string to translate into alien language: ");
    fgets(input_str, 1000, stdin);

    // Remove newline character from input string
    input_str[strcspn(input_str, "\n")] = '\0';

    // Translate input string into alien language
    translate_to_alien(input_str, output_str);

    // Check if the translated string is a palindrome
    if (is_palindrome_alien(output_str)) {
        printf("The translated string is a palindrome in alien language.\n");
    } else {
        printf("The translated string is not a palindrome in alien language.\n");
    }

    // Reverse the translated string
    reverse_string(output_str);

    // Check if the reversed string is a palindrome
    if (is_palindrome(output_str)) {
        printf("The reversed string is a palindrome in English.\n");
    } else {
        printf("The reversed string is not a palindrome in English.\n");
    }

    // Print the reversed string
    printf("Reversed string: %s\n", output_str);

    return 0;
}