//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_LENGTH 1000

/* Function to remove spaces and punctuation from a string */
void clean_string(char* str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

/* Function to check if a string is a palindrome */
bool is_palindrome(char* str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return false;
        }
    }
    return true;
}

/* Function to print a string in reverse order */
void print_reverse(char* str) {
    int i, j;
    for (i = strlen(str) - 1, j = 0; i >= j; i--, j++) {
        printf("%c", str[i]);
    }
}

int main() {
    char input_string[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);
    clean_string(input_string);
    if (is_palindrome(input_string)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }
    printf("Input string in reverse order: ");
    print_reverse(input_string);
    return 0;
}