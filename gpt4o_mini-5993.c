//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 256

// Function to remove vowels from a string
void remove_vowels(char *str) {
    char *dest = str; // Pointer to write the new string
    while (*str) {
        if (*str != 'a' && *str != 'e' && *str != 'i' && *str != 'o' && *str != 'u' &&
            *str != 'A' && *str != 'E' && *str != 'I' && *str != 'O' && *str != 'U') {
            *dest++ = *str; // Copy character if not a vowel
        }
        str++;
    }
    *dest = '\0'; // Null-terminate the new string
}

// Function to reverse a string
void reverse_string(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to count words in a string
int count_words(const char *str) {
    int count = 0;
    int in_word = 0;
    while (*str) {
        if (*str == ' ' || *str == '\n' || *str == '\t') {
            in_word = 0; // We're outside a word
        } else if (in_word == 0) {
            in_word = 1; // We're starting a new word
            count++;
        }
        str++;
    }
    return count;
}

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = *str - 32; // Convert to uppercase
        }
        str++;
    }
}

// Function to display string stats
void display_string_stats(const char *str) {
    int length = strlen(str);
    int word_count = count_words(str);
    printf("String Length: %d\n", length);
    printf("Word Count: %d\n", word_count);
}

// Main function to drive the string manipulation program
int main() {
    char input_string[MAX_STRING_LENGTH];

    printf("Welcome to the Visionary String Manipulation Program!\n");
    printf("Please enter a string (up to 255 characters):\n");
    fgets(input_string, MAX_STRING_LENGTH, stdin);

    // Remove trailing newline if present
    size_t len = strlen(input_string);
    if (len > 0 && input_string[len - 1] == '\n') {
        input_string[len - 1] = '\0';
    }

    // Display original string stats
    printf("\nOriginal String: '%s'\n", input_string);
    display_string_stats(input_string);

    // Manipulate the string
    remove_vowels(input_string);
    printf("\nString after removing vowels: '%s'\n", input_string);
    display_string_stats(input_string);

    // Reverse the string
    reverse_string(input_string);
    printf("\nReversed String: '%s'\n", input_string);
    display_string_stats(input_string);

    // Convert to uppercase
    to_uppercase(input_string);
    printf("\nUppercase String: '%s'\n", input_string);
    display_string_stats(input_string);

    printf("\nThank you for using the Visionary String Manipulation Program!\n");
    return 0;
}