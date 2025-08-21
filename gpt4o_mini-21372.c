//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

void getInput(char *buffer, size_t size) {
    printf("Enter a string (max %zu characters): ", size - 1);
    fgets(buffer, size, stdin);
    
    // Remove newline character if present
    buffer[strcspn(buffer, "\n")] = '\0';
}

void reverseString(char *str) {
    int len = strlen(str);
    char temp;

    for (int i = 0; i < len / 2; i++) {
        temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] -= 32; // Convert to uppercase
        }
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32; // Convert to lowercase
        }
    }
}

void countVowelsAndConsonants(char *str, int *vowels, int *consonants) {
    *vowels = 0;
    *consonants = 0;

    for (int i = 0; str[i]; i++) {
        char ch = str[i];
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
            if (ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U' ||
                ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                (*vowels)++;
            } else {
                (*consonants)++;
            }
        }
    }
}

void printStringInfo(char *str) {
    int vowels, consonants;
    countVowelsAndConsonants(str, &vowels, &consonants);
    printf("String: \"%s\"\n", str);
    printf("Vowels: %d\n", vowels);
    printf("Consonants: %d\n", consonants);
}

int main() {
    char inputString[MAX_STRING_LENGTH];
    
    printf("Welcome to the String Manipulation Program!\n");
    getInput(inputString, sizeof(inputString));

    printf("\nYou entered: \"%s\"\n", inputString);

    reverseString(inputString);
    printf("Reversed String: \"%s\"\n", inputString);

    toUpperCase(inputString);
    printf("Uppercase String: \"%s\"\n", inputString);

    toLowerCase(inputString);
    printf("Lowercase String: \"%s\"\n", inputString);

    printStringInfo(inputString);

    // Resetting the original string for further manipulations
    getInput(inputString, sizeof(inputString));
    printf("\nNow performing another operation...\n");
    
    reverseString(inputString);
    toUpperCase(inputString);
    printStringInfo(inputString);

    printf("\nExiting the String Manipulation Program. Goodbye!\n");
    return 0;
}