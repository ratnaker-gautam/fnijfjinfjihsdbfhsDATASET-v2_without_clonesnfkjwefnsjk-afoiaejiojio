//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to reverse a string
void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        if (str[i] != str[n - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// Function to concatenate two strings
char* concatenate_strings(char *str1, char *str2) {
    char *result = (char *)malloc(strlen(str1) + strlen(str2) + 1);
    if (result == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strcpy(result, str1);
    strcat(result, str2);
    return result;
}

// Function to count vowels in a string
int count_vowels(char *str) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u' ||
            str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
            count++;
        }
    }
    return count;
}

// Function to replace all occurrences of a substring with another substring
void replace_substring(char *str, const char *old, const char *new) {
    char buffer[MAX_LENGTH];
    char *pos;

    while ((pos = strstr(str, old)) != NULL) {
        strcpy(buffer, str);
        int index = pos - str;
        str[index] = '\0';
        strcat(str, new);
        strcat(str, buffer + index + strlen(old));
    }
}

int main() {
    char str1[MAX_LENGTH];
    char str2[MAX_LENGTH];
    char choice;

    printf("Enter the first string: ");
    fgets(str1, MAX_LENGTH, stdin);
    str1[strcspn(str1, "\n")] = '\0'; // Remove newline character

    printf("Enter the second string: ");
    fgets(str2, MAX_LENGTH, stdin);
    str2[strcspn(str2, "\n")] = '\0'; // Remove newline character

    do {
        printf("\nPerform the following operations:\n");
        printf("1. Convert to uppercase\n");
        printf("2. Reverse string\n");
        printf("3. Check if palindrome\n");
        printf("4. Concatenate with another string\n");
        printf("5. Count vowels\n");
        printf("6. Replace substring in first string\n");
        printf("7. Exit\n");
        printf("Enter your choice (1-7): ");
        choice = getchar();
        getchar(); // Consume newline

        switch (choice) {
            case '1':
                to_uppercase(str1);
                printf("Uppercase: %s\n", str1);
                break;
            case '2':
                reverse_string(str1);
                printf("Reversed: %s\n", str1);
                break;
            case '3':
                if (is_palindrome(str1)) {
                    printf("The first string is a palindrome.\n");
                } else {
                    printf("The first string is not a palindrome.\n");
                }
                break;
            case '4': {
                char *result = concatenate_strings(str1, str2);
                printf("Concatenated string: %s\n", result);
                free(result);
                break;
            }
            case '5':
                printf("Number of vowels in the first string: %d\n", count_vowels(str1));
                break;
            case '6': {
                char old[MAX_LENGTH], new[MAX_LENGTH];
                printf("Enter substring to replace: ");
                fgets(old, MAX_LENGTH, stdin);
                old[strcspn(old, "\n")] = '\0'; // Remove newline
                printf("Enter new substring: ");
                fgets(new, MAX_LENGTH, stdin);
                new[strcspn(new, "\n")] = '\0'; // Remove newline

                replace_substring(str1, old, new);
                printf("Modified string: %s\n", str1);
                break;
            }
            case '7':
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != '7');

    return 0;
}