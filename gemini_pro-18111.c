//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: thoughtful
#include <stdio.h>
#include <string.h>

// A function to reverse a string
void reverse(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// A function to check if a string is a palindrome
int is_palindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// A function to print the longest palindromic substring of a string
void print_longest_palindrome(char *str) {
    int len = strlen(str);
    int longest_palindrome_start = 0;
    int longest_palindrome_length = 1;
    for (int i = 0; i < len; i++) {
        for (int j = i + 1; j < len; j++) {
            if (is_palindrome(str + i) && j - i + 1 > longest_palindrome_length) {
                longest_palindrome_start = i;
                longest_palindrome_length = j - i + 1;
            }
        }
    }
    printf("The longest palindromic substring of '%s' is '%.*s'.\n", str, longest_palindrome_length, str + longest_palindrome_start);
}

int main() {
    char str[] = "Hello, world!";
    printf("The original string is '%s'.\n", str);
    
    // Reverse the string
    reverse(str);
    printf("The reversed string is '%s'.\n", str);
    
    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    
    // Print the longest palindromic substring of the string
    print_longest_palindrome(str);
    
    return 0;
}