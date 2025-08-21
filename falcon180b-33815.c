//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: modular
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000 // Maximum length of input string

// Function to check if a character is a letter or a digit
int is_valid_char(char c) {
    if (isalnum(c)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to reverse a string
void reverse_string(char* str) {
    int i, j;
    char temp;
    
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i, j;
    char temp;
    
    reverse_string(str);
    
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }
    
    return 1;
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin); // Read input from user
    
    if (is_palindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    
    return 0;
}