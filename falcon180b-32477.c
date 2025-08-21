//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

int main() {
    char str[MAX_SIZE];
    int i, j, k;

    printf("Enter a string: ");
    fgets(str, MAX_SIZE, stdin);

    printf("Original string: %s\n", str);

    // Reverse the string
    for (i = strlen(str) - 1, j = 0; i >= j; i--, j++) {
        str[i] = str[i] + str[j];
        str[j] = str[i] - str[j];
        str[i] = str[i] - str[j];
    }

    printf("Reversed string: %s\n", str);

    // Convert to uppercase
    for (i = 0; str[i]!= '\0'; i++) {
        str[i] = toupper(str[i]);
    }

    printf("Uppercase string: %s\n", str);

    // Count the number of vowels
    int vowelCount = 0;
    for (i = 0; str[i]!= '\0'; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            vowelCount++;
        }
    }

    printf("Number of vowels: %d\n", vowelCount);

    // Replace all occurrences of a character with another character
    char replaceChar = 'a';
    char newChar = 'b';

    for (i = 0; str[i]!= '\0'; i++) {
        if (str[i] == replaceChar) {
            str[i] = newChar;
        }
    }

    printf("Replaced string: %s\n", str);

    // Concatenate two strings
    char str1[MAX_SIZE];
    char str2[MAX_SIZE];

    printf("Enter first string: ");
    fgets(str1, MAX_SIZE, stdin);

    printf("Enter second string: ");
    fgets(str2, MAX_SIZE, stdin);

    strcat(str1, str2);

    printf("Concatenated string: %s\n", str1);

    return 0;
}