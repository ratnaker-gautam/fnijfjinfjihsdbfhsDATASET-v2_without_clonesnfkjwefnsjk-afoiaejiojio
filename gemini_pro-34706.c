//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string in place
void reverse_str(char* str) {
    int i, len = strlen(str);
    for (i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

// Function to find the longest palindrome in a string
char* longest_palindrome(char* str) {
    int len = strlen(str);
    int max_len = 0;
    char* longest = NULL;

    for (int i = 0; i < len; i++) {
        for (int j = i + 1; j <= len; j++) {
            char* substring = strndup(str + i, j - i);
            if (is_palindrome(substring) && strlen(substring) > max_len) {
                max_len = strlen(substring);
                longest = substring;
            }
            free(substring);
        }
    }

    return longest;
}

int main() {
    char str[] = "I love palindrome";

    printf("Original string: %s\n", str);

    reverse_str(str);
    printf("Reversed string: %s\n", str);

    if (is_palindrome(str)) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    char* longest = longest_palindrome(str);
    printf("The longest palindrome in the string is: %s\n", longest);

    free(longest);

    return 0;
}