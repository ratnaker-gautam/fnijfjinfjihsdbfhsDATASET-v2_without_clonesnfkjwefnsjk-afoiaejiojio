//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverse_string(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    // Swap characters until the middle of the string is reached
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i = 0;
    int j = strlen(str) - 1;

    // Compare characters from both ends of the string
    while (i < j) {
        if (str[i]!= str[j]) {
            return 0; // Not a palindrome
        }
        i++;
        j--;
    }

    return 1; // Palindrome
}

// Function to remove all vowels from a string
void remove_vowels(char* str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u' || str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
            str[i] = '\0';
        }
        i++;
    }
}

int main() {
    char str1[100] = "racecar";
    char str2[100] = "hello world";
    char str3[100] = "A man a plan a canal Panama";

    printf("Original string 1: %s\n", str1);
    reverse_string(str1);
    printf("Reversed string 1: %s\n", str1);

    printf("Original string 2: %s\n", str2);
    remove_vowels(str2);
    printf("String 2 without vowels: %s\n", str2);

    printf("Original string 3: %s\n", str3);
    if (is_palindrome(str3)) {
        printf("String 3 is a palindrome.\n");
    } else {
        printf("String 3 is not a palindrome.\n");
    }

    return 0;
}