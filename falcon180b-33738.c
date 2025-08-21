//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

// Function to remove all vowels from a given string
void remove_vowels(char *str) {
    int i = 0;
    while (*(str + i)!= '\0') {
        if (*(str + i) == 'a' || *(str + i) == 'e' || *(str + i) == 'i' || *(str + i) == 'o' || *(str + i) == 'u' || *(str + i) == 'A' || *(str + i) == 'E' || *(str + i) == 'I' || *(str + i) == 'O' || *(str + i) == 'U') {
            *(str + i) = '\0';
        }
        i++;
    }
}

// Function to reverse a given string
void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = *(str + i);
        *(str + i) = *(str + j);
        *(str + j) = temp;
        i++;
        j--;
    }
}

// Function to check if a given string is a palindrome
bool is_palindrome(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        if (*(str + i)!= *(str + j)) {
            return false;
        }
        i++;
        j--;
    }
    return true;
}

int main() {
    char str[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Remove all vowels from the string
    remove_vowels(str);

    // Reverse the string
    reverse_string(str);

    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}