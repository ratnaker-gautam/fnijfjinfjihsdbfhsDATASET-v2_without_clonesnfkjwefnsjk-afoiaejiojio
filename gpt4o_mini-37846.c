//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

void to_uppercase(char *str) {
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}

void to_lowercase(char *str) {
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

void reverse_string(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

void concatenate_strings(char *dest, const char *src) {
    while (*dest) dest++; // Go to the end of the destination string
    while ((*dest++ = *src++)); // Copy the source string to the end
}

void copy_string(char *dest, const char *src) {
    while ((*dest++ = *src++)); // Copy the source string to destination
}

void print_menu() {
    printf("~~~ String Manipulation Program ~~~\n");
    printf("1. Convert to Uppercase\n");
    printf("2. Convert to Lowercase\n");
    printf("3. Reverse String\n");
    printf("4. Concatenate Strings\n");
    printf("5. Copy String\n");
    printf("6. Exit\n");
    printf("Select an option (1-6): ");
}

int main() {
    char str1[MAX_LENGTH], str2[MAX_LENGTH], choice;
    
    printf("Enter the first string (max %d characters): ", MAX_LENGTH - 1);
    fgets(str1, MAX_LENGTH, stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove trailing newline

    while (1) {
        print_menu();
        choice = getchar();
        getchar(); // consume newline after getchar

        switch (choice) {
            case '1':
                to_uppercase(str1);
                printf("Uppercase: %s\n\n", str1);
                break;
            case '2':
                to_lowercase(str1);
                printf("Lowercase: %s\n\n", str1);
                break;
            case '3':
                reverse_string(str1);
                printf("Reversed: %s\n\n", str1);
                break;
            case '4':
                printf("Enter the second string (max %d characters): ", MAX_LENGTH - 1);
                fgets(str2, MAX_LENGTH, stdin);
                str2[strcspn(str2, "\n")] = 0; // Remove trailing newline
                char concatenated[MAX_LENGTH * 2];
                copy_string(concatenated, str1);
                concatenate_strings(concatenated, str2);
                printf("Concatenated: %s\n\n", concatenated);
                break;
            case '5':
                printf("Enter the destination string (max %d characters): ", MAX_LENGTH - 1);
                fgets(str2, MAX_LENGTH, stdin);
                str2[strcspn(str2, "\n")] = 0; // Remove trailing newline
                copy_string(str2, str1);
                printf("Copied string: %s\n\n", str2);
                break;
            case '6':
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please select a valid option.\n\n");
                break;
        }
    }
    return 0;
}