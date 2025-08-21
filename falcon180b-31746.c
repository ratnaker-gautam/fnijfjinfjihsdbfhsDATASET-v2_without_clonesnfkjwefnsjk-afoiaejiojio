//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove all non-alphabetic characters from a string
void removeNonAlphabet(char* str) {
    int i = 0;
    while (str[i]) {
        if (!isalpha(str[i])) {
            str[i] = '\0';
        }
        i++;
    }
}

// Function to reverse a string
void reverseString(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    removeNonAlphabet(str);
    reverseString(str);
    int i = 0;
    while (str[i]!= '\0') {
        if (tolower(str[i])!= tolower(str[strlen(str) - i - 1])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char input[100];
    printf("Enter a string: ");
    fgets(input, 100, stdin);
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    return 0;
}