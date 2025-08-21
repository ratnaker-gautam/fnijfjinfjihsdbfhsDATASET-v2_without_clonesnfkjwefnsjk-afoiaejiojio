//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to read a line of text from the user
void read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        perror("Error reading input");
        exit(1);
    }
    // Remove newline character if present
    buffer[strcspn(buffer, "\n")] = 0; 
}

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char) str[i]);
    }
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to reverse a string
void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to count vowels in a string
int count_vowels(const char *str) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        char ch = tolower((unsigned char) str[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
    }
    return count;
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

// Function to concatenate two strings with a space in between
void concatenate_with_space(const char *str1, const char *str2, char *result) {
    sprintf(result, "%s %s", str1, str2);
}

// Main program
int main() {
    char input1[100], input2[100];
    char combined[200];
    
    // Read two strings from user
    printf("Enter the first string: ");
    read_line(input1, sizeof(input1));
    
    printf("Enter the second string: ");
    read_line(input2, sizeof(input2));
    
    // Display input strings
    printf("You entered:\n1: %s\n2: %s\n", input1, input2);
    
    // Convert to uppercase
    to_uppercase(input1);
    printf("Uppercase first string: %s\n", input1);
    
    // Convert to lowercase
    to_lowercase(input2);
    printf("Lowercase second string: %s\n", input2);
    
    // Reverse strings
    reverse_string(input1);
    printf("Reversed first string: %s\n", input1);
    
    reverse_string(input2);
    printf("Reversed second string: %s\n", input2);
    
    // Count vowels
    int count1 = count_vowels(input1);
    int count2 = count_vowels(input2);
    printf("Vowel count in first string: %d\n", count1);
    printf("Vowel count in second string: %d\n", count2);
    
    // Check for palindrome
    if (is_palindrome(input1)) {
        printf("The first string is a palindrome.\n");
    } else {
        printf("The first string is not a palindrome.\n");
    }
    
    if (is_palindrome(input2)) {
        printf("The second string is a palindrome.\n");
    } else {
        printf("The second string is not a palindrome.\n");
    }

    // Concatenate strings
    concatenate_with_space(input1, input2, combined);
    printf("Concatenated string: %s\n", combined);
    
    return 0;
}