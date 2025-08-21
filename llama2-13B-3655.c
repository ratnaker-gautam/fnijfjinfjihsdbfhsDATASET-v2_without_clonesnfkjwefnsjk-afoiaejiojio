//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 1024

int main() {
    char *str1 = "The quick brown fox jumps over the lazy dog";
    char *str2 = "A string with numbers and special characters: 3.14159 - 2*2 + 5";
    char *str3 = "A long sentence with multiple words and punctuation: The cat sat on the mat and purred contentedly.";

    // Example 1: Print the string with each word capitalized
    printf("Original string: %s\n", str1);
    capitalize_string(str1);
    printf("Capitalized string: %s\n", str1);

    // Example 2: Print the string with each word reversed
    printf("Original string: %s\n", str2);
    reverse_string(str2);
    printf("Reversed string: %s\n", str2);

    // Example 3: Print the string with each word replaced by its ASCII code
    printf("Original string: %s\n", str3);
    replace_ascii_codes(str3);
    printf("ASCII-coded string: %s\n", str3);

    return 0;
}

// Function to capitalize each word in a string
void capitalize_string(char *str) {
    char *p = str;
    char *q = str;

    while (*p != '\0') {
        if (*p == ' ' || *p == '\n' || *p == '\t') {
            *p = toupper(*p);
        }
        p++;
    }
}

// Function to reverse a string
void reverse_string(char *str) {
    char *p = str;
    char *q = str + strlen(str) - 1;

    while (p < q) {
        char temp = *p;
        *p = *q;
        *q = temp;
        p++;
        q--;
    }
}

// Function to replace each word with its ASCII code
void replace_ascii_codes(char *str) {
    char *p = str;
    char *q = str;

    while (*p != '\0') {
        int ascii_code = (int)p;
        *p = (char)ascii_code;
        p++;
    }
}