//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function to reverse a string using recursion
void reverseString(char *str, int start, int end) {
    char temp;

    if (start >= end) {
        return;
    }

    temp = str[start];
    str[start] = str[end];
    str[end] = temp;

    reverseString(str, start + 1, end - 1);
}

// Function to print the ASCII value of each character in a string
void printAsciiValues(char *str) {
    int len = strlen(str);

    for (int i = 0; i < len; i++) {
        printf("%c = %d\n", str[i], (int)str[i]);
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int len = strlen(str);

    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }

    return 1;
}

// Function to copy a substring from one string to another
void copySubstring(char *dest, char *src, int start, int length) {
    int i;

    for (i = 0; i < length; i++) {
        dest[i] = src[start + i];
    }

    dest[i] = '\0';
}

int main() {
    char str1[MAX_LEN] = "Able was I ere I saw Elba";
    char str2[MAX_LEN] = "";
    char str3[MAX_LEN] = "Hello, World!";

    printf("Original string: %s\n", str1);

    // Reverse the string using recursion
    reverseString(str1, 0, strlen(str1) - 1);
    printf("Reversed string: %s\n", str1);

    // Print the ASCII values of each character in the string
    printf("ASCII values of '%s':\n", str3);
    printAsciiValues(str3);

    // Check if the string is a palindrome
    printf("Is '%s' a palindrome? %s\n", str3, isPalindrome(str3) ? "Yes" : "No");

    // Copy a substring from str1 to str2
    copySubstring(str2, str1, 17, 6);
    printf("Substring of '%s' from index 17 to 22: %s\n", str1, str2);

    return 0;
}