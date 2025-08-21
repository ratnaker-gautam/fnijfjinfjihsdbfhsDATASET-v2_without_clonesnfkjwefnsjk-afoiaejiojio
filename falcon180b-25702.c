//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function to reverse a string
void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

// Function to remove all vowels from a string
void remove_vowels(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (tolower(str[i]) == 'a' || tolower(str[i]) == 'e' || tolower(str[i]) == 'i' || tolower(str[i]) == 'o' || tolower(str[i]) == 'u') {
            str[i] = '\0';
        }
        i++;
    }
}

// Function to count the number of words in a string
int count_words(char *str) {
    int count = 0;
    int i = 0;
    while (str[i]!= '\0') {
        if (isspace(str[i])) {
            count++;
        }
        i++;
    }
    return count;
}

int main() {
    char str[MAX_SIZE];

    // Get input from user
    printf("Enter a string: ");
    fgets(str, MAX_SIZE, stdin);

    // Remove newline character
    str[strcspn(str, "\n")] = '\0';

    // Reverse the string
    reverse_string(str);

    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Remove all vowels from the string
    remove_vowels(str);

    // Count the number of words in the string
    int word_count = count_words(str);

    // Print the modified string and the word count
    printf("Modified string: %s\n", str);
    printf("Number of words: %d\n", word_count);

    return 0;
}