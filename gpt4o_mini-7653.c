//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to reverse a string
void reverseString(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to convert string to uppercase
void toUppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to convert string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count words in a string
int countWords(const char *str) {
    int count = 0;
    int inWord = 0;
    
    for (const char *ptr = str; *ptr; ptr++) {
        if (isspace(*ptr) || *ptr == '\0') {
            if (inWord) {
                count++;
                inWord = 0;
            }
        } else {
            inWord = 1;
        }
    }
    
    if (inWord) {
        count++;
    }
    
    return count;
}

// Function to find a substring within a string
int findSubstring(const char *str, const char *substr) {
    char *pos = strstr(str, substr);
    return pos ? (pos - str) : -1;  // return index or -1 if not found
}

int main() {
    char input[256];
    char choice;
    
    printf("Welcome to the C String Manipulation Program!\n");
    printf("Please enter a string (max 255 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = '\0';

    while (1) {
        printf("\nChoose an operation:\n");
        printf("1. Reverse the string\n");
        printf("2. Convert to uppercase\n");
        printf("3. Convert to lowercase\n");
        printf("4. Count the number of words\n");
        printf("5. Find a substring\n");
        printf("6. Exit\n");
        printf("Your choice: ");
        choice = getchar();
        getchar(); // Clear the newline
        
        switch (choice) {
            case '1':
                reverseString(input);
                printf("Reversed String: \"%s\"\n", input);
                break;
            case '2':
                toUppercase(input);
                printf("Uppercase String: \"%s\"\n", input);
                break;
            case '3':
                toLowercase(input);
                printf("Lowercase String: \"%s\"\n", input);
                break;
            case '4':
                printf("Number of words: %d\n", countWords(input));
                break;
            case '5': {
                char substring[256];
                printf("Enter the substring to find: ");
                fgets(substring, sizeof(substring), stdin);
                substring[strcspn(substring, "\n")] = '\0';
                
                int index = findSubstring(input, substring);
                if (index != -1) {
                    printf("Substring found at index: %d\n", index);
                } else {
                    printf("Substring not found.\n");
                }
                break;
            }
            case '6':
                printf("Exiting the program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
        
        // Prompt for another operation
        printf("\nWould you like to perform another operation? (y/n): ");
        choice = getchar();
        getchar(); // Clear newline
        if (choice != 'y' && choice != 'Y') {
            printf("Exiting the program. Goodbye!\n");
            break;
        }
    }

    return 0;
}