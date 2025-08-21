//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void to_uppercase(char *str);
void to_lowercase(char *str);
void reverse_string(char *str);
void concatenate_strings(const char *str1, const char *str2, char *result);
void find_substring(const char *str, const char *sub);
void count_words(const char *str);

int main() {
    char input_string[MAX_LENGTH];
    char input_string2[MAX_LENGTH];
    char result_string[2 * MAX_LENGTH]; // To hold concatenated result
    char choice;
    
    printf("Welcome to the C String Manipulation Program!\n");
    
    while (1) {
        printf("\nEnter a string (max %d characters): ", MAX_LENGTH - 1);
        fgets(input_string, sizeof(input_string), stdin);
        
        // Remove newline character from input string if it exists
        input_string[strcspn(input_string, "\n")] = 0;

        printf("\nChoose an operation:\n");
        printf("1. Convert to uppercase\n");
        printf("2. Convert to lowercase\n");
        printf("3. Reverse string\n");
        printf("4. Concatenate with another string\n");
        printf("5. Find a substring\n");
        printf("6. Count words\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        choice = getchar();
        getchar(); // Clear the newline character after choice input
        
        switch (choice) {
            case '1':
                to_uppercase(input_string);
                printf("Uppercase: %s\n", input_string);
                break;
            case '2':
                to_lowercase(input_string);
                printf("Lowercase: %s\n", input_string);
                break;
            case '3':
                reverse_string(input_string);
                printf("Reversed: %s\n", input_string);
                break;
            case '4':
                printf("Enter another string (max %d characters): ", MAX_LENGTH - 1);
                fgets(input_string2, sizeof(input_string2), stdin);
                input_string2[strcspn(input_string2, "\n")] = 0; // Remove newline

                concatenate_strings(input_string, input_string2, result_string);
                printf("Concatenated String: %s\n", result_string);
                break;
            case '5':
                printf("Enter a substring to find: ");
                fgets(input_string2, sizeof(input_string2), stdin);
                input_string2[strcspn(input_string2, "\n")] = 0; // Remove newline

                find_substring(input_string, input_string2);
                break;
            case '6':
                count_words(input_string);
                break;
            case '7':
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}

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

void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

void concatenate_strings(const char *str1, const char *str2, char *result) {
    strcpy(result, str1);   // Copy first string
    strcat(result, str2);   // Append second string
}

void find_substring(const char *str, const char *sub) {
    char *pos = strstr(str, sub);
    if (pos) {
        printf("Substring found at position: %ld\n", pos - str);
    } else {
        printf("Substring not found.\n");
    }
}

void count_words(const char *str) {
    int count = 0;
    const char *ptr = str;
    
    while (*ptr) {
        while (*ptr && isspace(*ptr)) ptr++; // Skip whitespace
        if (*ptr) count++; // Count the word
        while (*ptr && !isspace(*ptr)) ptr++; // Skip non-whitespace
    }
    
    printf("Number of words: %d\n", count);
}