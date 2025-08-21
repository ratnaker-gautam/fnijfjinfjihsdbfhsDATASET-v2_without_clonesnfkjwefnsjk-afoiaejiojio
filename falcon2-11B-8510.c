//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverseString(char* str, int len) {
    int i;
    int j;
    char temp;

    for (i = 0; i < len / 2; i++) {
        j = len - i - 1;
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str, int len) {
    int i;
    int j;
    int k;

    for (i = 0, j = len - 1, k = 0; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            k = 1;
            break;
        }
    }

    return k == 0;
}

int main() {
    char str[100];
    int len;

    // Get input string
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Get string length
    len = strlen(str);

    // Check if string is empty
    if (len == 0) {
        printf("Error: Empty string\n");
        return 1;
    }

    // Reverse the string
    reverseString(str, len);

    // Check if string is a palindrome
    if (isPalindrome(str, len)) {
        printf("The string is a palindrome\n");
    } else {
        printf("The string is not a palindrome\n");
    }

    return 0;
}