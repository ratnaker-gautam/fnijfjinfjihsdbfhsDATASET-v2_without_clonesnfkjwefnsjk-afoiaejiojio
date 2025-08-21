//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to calculate the length of a string
int string_length(const char *str) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

// Function to concatenate two strings
char* string_concatenate(char *dest, const char *src) {
    int dest_len = string_length(dest);
    int src_len = string_length(src);
    char *result = (char *)malloc((dest_len + src_len + 1) * sizeof(char));
    if (!result) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    
    strcpy(result, dest);
    strcat(result, src);
    return result;
}

// Function to reverse a string
void reverse_string(char *str) {
    int len = string_length(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = string_length(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// Function to remove spaces from a string
void remove_spaces(char *str) {
    char *source = str, *dest = str;
    while (*source) {
        if (*source != ' ') {
            *dest++ = *source;
        }
        source++;
    }
    *dest = '\0'; // Null-terminate the string
}

// Function to split a string into words
void split_string(const char *str) {
    char *temp_str = strdup(str);
    char *token = strtok(temp_str, " ");
    
    while (token != NULL) {
        printf("Word: %s\n", token);
        token = strtok(NULL, " ");
    }
    free(temp_str);
}

int main() {
    char input_str[100];
    printf("Enter a string (max 100 characters): ");
    fgets(input_str, sizeof(input_str), stdin);

    // Remove the newline character from the input
    input_str[strcspn(input_str, "\n")] = 0;

    // Convert to uppercase
    to_uppercase(input_str);
    printf("Uppercase: %s\n", input_str);

    // Reversed string
    reverse_string(input_str);
    printf("Reversed: %s\n", input_str);

    // Check if palindrome
    if (is_palindrome(input_str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Remove spaces
    char str_with_spaces[100];
    printf("Enter a string with spaces: ");
    fgets(str_with_spaces, sizeof(str_with_spaces), stdin);
    str_with_spaces[strcspn(str_with_spaces, "\n")] = 0;
    
    remove_spaces(str_with_spaces);
    printf("String without spaces: %s\n", str_with_spaces);

    // Splitting a string into words
    printf("Splitting the string into words:\n");
    split_string(str_with_spaces);

    // Concatenate two strings
    char str1[100], str2[100];
    printf("Enter first string to concatenate: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = 0;

    printf("Enter second string to concatenate: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = 0;

    char *concatenated_str = string_concatenate(str1, str2);
    printf("Concatenated String: %s\n", concatenated_str);
    
    // Free allocated memory
    free(concatenated_str);

    return 0;
}