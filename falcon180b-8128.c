//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000 // Maximum length of input string

// Function to remove non-alphanumeric characters and convert to lowercase
void clean_string(char* str) {
    int i = 0, j = 0;
    while (*(str+i)!= '\0') {
        if (isalnum(*(str+i))) {
            *(str+j) = tolower(*(str+i));
            j++;
        }
        i++;
    }
    *(str+j) = '\0';
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i = 0, j = strlen(str)-1;
    while (i < j) {
        if (*(str+i)!= *(str+j)) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

int main() {
    char input[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Clean input string
    clean_string(input);

    // Check if input string is a palindrome
    if (is_palindrome(input)) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}