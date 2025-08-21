//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024

// Function to generate a random string
void generate_random_string(char *str) {
    srand(time(NULL));
    int len = 1 + (rand() % 10);
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[len] = '\0';
}

// Function to reverse a string
void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to capitalize all words in a string
void capitalize_words(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

int main() {
    char str1[MAX_STRING_LENGTH];
    char str2[MAX_STRING_LENGTH];
    char str3[MAX_STRING_LENGTH];

    // Generate a random string
    generate_random_string(str1);

    // Reverse the string
    reverse_string(str1);

    // Capitalize all words in the string
    capitalize_words(str1);

    // Print the original and reversed strings
    printf("Original string: %s\n", str1);
    printf("Reversed string: %s\n", str2);

    // Generate a second random string
    generate_random_string(str3);

    // Mix the two strings
    strcat(str2, str3);

    // Print the mixed string
    printf("Mixed string: %s\n", str2);

    return 0;
}