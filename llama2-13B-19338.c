//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Define a happy face character
#define HAPPY_FACE ':'

// Define a sad face character
#define SAD_FACE '('

// Define a neutral face character
#define NEUTRAL_FACE '.'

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

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }

    return 1;
}

// Function to check if a string is a happy string
int is_happy(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] == HAPPY_FACE) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a string is a sad string
int is_sad(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] == SAD_FACE) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a string is a neutral string
int is_neutral(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] == NEUTRAL_FACE) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char str[MAX_LENGTH];
    int happy, sad, neutral;

    // Get a string from the user
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Check if the string is a happy string
    happy = is_happy(str);
    if (happy) {
        printf("The string is a happy string!\n");
    } else {
        printf("The string is not a happy string.\n");
    }

    // Check if the string is a sad string
    sad = is_sad(str);
    if (sad) {
        printf("The string is a sad string!\n");
    } else {
        printf("The string is not a sad string.\n");
    }

    // Check if the string is a neutral string
    neutral = is_neutral(str);
    if (neutral) {
        printf("The string is a neutral string!\n");
    } else {
        printf("The string is not a neutral string.\n");
    }

    // Reverse the string
    reverse_string(str);

    // Print the original and reversed strings
    printf("Original string: %s\n", str);
    printf("Reversed string: %s\n", str);

    return 0;
}