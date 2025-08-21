//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to extract all palindromic substrings from a given string
void extract_palindromes(char *str) {
    int i, j, k;
    char temp[MAX_LENGTH];

    for (i = 0; i < strlen(str); i++) {
        // Find the starting index of the current substring
        j = i;
        while (str[j] == str[i]) {
            j++;
        }

        // Check if the substring is a palindrome
        if (str[j] == str[i]) {
            // Yes, it's a palindrome! Extract it and reverse it
            for (k = i; k < j; k++) {
                temp[k - i] = str[k];
            }
            reverse_string(temp);
            printf("%s\n", temp);
        }
    }
}

int main() {
    char str[MAX_LENGTH];

    // Get a line of text from the user
    printf("Enter a line of text: ");
    fgets(str, MAX_LENGTH, stdin);

    // Extract all palindromic substrings from the text
    extract_palindromes(str);

    return 0;
}