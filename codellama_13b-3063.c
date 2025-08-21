//Code Llama-13B DATASET v1.0 Category: String manipulation ; Style: unmistakable
/*
 * Unique C String Manipulation Example Program
 *
 * This program demonstrates various string manipulation techniques in C.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char str1[] = "Hello, World!";
    char str2[] = "This is a test string.";
    char str3[] = "abcdefghijklmnopqrstuvwxyz";

    // Concatenate two strings
    printf("Concatenated string: %s\n", strcat(str1, str2));

    // Split a string into an array of substrings
    char* substrs[10];
    int num_substrs = split(str3, substrs, 10);
    printf("Number of substrings: %d\n", num_substrs);
    for (int i = 0; i < num_substrs; i++) {
        printf("Substring %d: %s\n", i, substrs[i]);
    }

    // Check if a string is a palindrome
    if (is_palindrome(str3)) {
        printf("String is a palindrome\n");
    } else {
        printf("String is not a palindrome\n");
    }

    // Reverse a string
    char rev_str[100];
    reverse_string(str3, rev_str);
    printf("Reversed string: %s\n", rev_str);

    // Check if a string is a permutation of another string
    if (is_permutation(str3, "abcdefghijklmnopqrstuvwxyz")) {
        printf("String is a permutation of another string\n");
    } else {
        printf("String is not a permutation of another string\n");
    }

    return 0;
}

// Split a string into an array of substrings
int split(char* str, char* substrs[], int max_substrs) {
    int substr_count = 0;
    char* curr_substr = strtok(str, " ");
    while (curr_substr != NULL && substr_count < max_substrs) {
        substrs[substr_count] = curr_substr;
        substr_count++;
        curr_substr = strtok(NULL, " ");
    }
    return substr_count;
}

// Check if a string is a palindrome
int is_palindrome(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

// Reverse a string
void reverse_string(char* str, char* rev_str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        rev_str[i] = str[len - 1 - i];
    }
}

// Check if a string is a permutation of another string
int is_permutation(char* str1, char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    if (len1 != len2) {
        return 0;
    }
    int count[26] = {0};
    for (int i = 0; i < len1; i++) {
        count[str1[i] - 'a']++;
        count[str2[i] - 'a']--;
    }
    for (int i = 0; i < 26; i++) {
        if (count[i] != 0) {
            return 0;
        }
    }
    return 1;
}