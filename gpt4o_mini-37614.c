//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Function to determine if the string is a palindrome
bool is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i]) != tolower(str[len - 1 - i])) {
            return false;
        }
    }
    return true;
}

// Function to count the vowels in a string
int count_vowels(const char *str) {
    int vowel_count = 0;
    const char *vowels = "aeiouAEIOU";
    while (*str) {
        if (strchr(vowels, *str)) {
            vowel_count++;
        }
        str++;
    }
    return vowel_count;
}

// Function to reverse a string
void reverse_string(const char *str, char *reversed) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        reversed[i] = str[len - 1 - i];
    }
    reversed[len] = '\0'; // Null-terminate the reversed string
}

int main() {
    char input[256];
    char reversed[256];
    
    printf("Welcome to the Smart String Analyzer!\n");
   
    while (true) {
        printf("\nPlease enter a string (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the newline character at the end
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Smart String Analyzer. Goodbye!\n");
            break;
        }

        // Analyzing the input string
        printf("Analyzing your string: \"%s\"\n", input);
        
        // Check if the string is a palindrome
        if (is_palindrome(input)) {
            printf("This string is a palindrome!\n");
        } else {
            printf("This string is not a palindrome.\n");
        }
        
        // Counting vowels
        int vowel_count = count_vowels(input);
        printf("This string contains %d vowels.\n", vowel_count);
        
        // Reverse the string
        reverse_string(input, reversed);
        printf("Reversed string: \"%s\"\n", reversed);
    }

    return 0;
}