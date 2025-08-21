//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void reverse_string(char *str, char *result) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        result[i] = str[len - i - 1];
    }
    result[len] = '\0';
}

void remove_whitespace(char *str) {
    char *dst = str;
    for (char *src = str; *src != '\0'; src++) {
        if (!isspace(*src)) {
            *dst++ = *src;
        }
    }
    *dst = '\0';
}

int count_vowels(char *str) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || 
            str[i] == 'O' || str[i] == 'U' || 
            str[i] == 'a' || str[i] == 'e' || str[i] == 'i' ||
            str[i] == 'o' || str[i] == 'u') {
            count++;
        }
    }
    return count;
}

void concatenate_strings(char *dest, const char *src) {
    while (*dest) {
        dest++;
    }
    while ((*dest++ = *src++));
}

void display_string_operations(char *original) {
    char upper[MAX_LEN];
    char lower[MAX_LEN];
    char reversed[MAX_LEN];
    char no_whitespace[MAX_LEN];
    
    // Convert to uppercase
    strcpy(upper, original);
    to_uppercase(upper);
    
    // Convert to lowercase
    strcpy(lower, original);
    to_lowercase(lower);
    
    // Reverse the string
    reverse_string(original, reversed);
    
    // Remove whitespace
    strcpy(no_whitespace, original);
    remove_whitespace(no_whitespace);

    // Count vowels
    int vowel_count = count_vowels(original);
    
    printf("Original String: %s\n", original);
    printf("Uppercase: %s\n", upper);
    printf("Lowercase: %s\n", lower);
    printf("Reversed: %s\n", reversed);
    printf("No Whitespace: %s\n", no_whitespace);
    printf("Number of Vowels: %d\n", vowel_count);
}

int main() {
    char input[MAX_LEN];

    printf("Enter a string (max length %d): ", MAX_LEN - 1);
    fgets(input, MAX_LEN, stdin);
    
    // Remove the newline character from the string if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    display_string_operations(input);
    
    return 0;
}