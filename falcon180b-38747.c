//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to remove white spaces and punctuation from a string
void remove_spaces_and_punctuations(char* str) {
    int i = 0, j = 0;
    while(str[i]) {
        if(!isspace(str[i]) &&!ispunct(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i = 0, j = strlen(str) - 1;
    while(i < j) {
        if(str[i]!= str[j]) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

// Function to reverse a string
void reverse_string(char* str) {
    int i = 0, j = strlen(str) - 1;
    while(i < j) {
        char temp = str[i];
        str[i++] = str[j];
        str[j--] = temp;
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove white spaces and punctuation
    remove_spaces_and_punctuations(input);

    // Check if the string is a palindrome
    if(is_palindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Reverse the string
    reverse_string(input);
    printf("The reversed string is: %s\n", input);

    return 0;
}