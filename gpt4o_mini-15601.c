//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void reverseString(char str[]);
void toUpperCase(char str[]);
int countVowels(char str[]);
void removeSpaces(char str[]);

int main() {
    char inputString[100];

    printf("Welcome to the String Manipulation Adventure!\n");
    printf("Please enter a string (max 99 characters): ");
    fgets(inputString, sizeof(inputString), stdin);

    // Remove the newline character from the input
    inputString[strcspn(inputString, "\n")] = '\0';

    printf("\nYou entered: %s\n", inputString);

    // Action 1: Reverse the string
    char reversedString[100];
    strcpy(reversedString, inputString);
    reverseString(reversedString);
    printf("Reversed String: %s\n", reversedString);

    // Action 2: Convert to uppercase
    char upperString[100];
    strcpy(upperString, inputString);
    toUpperCase(upperString);
    printf("Uppercase String: %s\n", upperString);

    // Action 3: Count the number of vowels
    int vowelCount = countVowels(inputString);
    printf("Number of vowels in the string: %d\n", vowelCount);

    // Action 4: Remove spaces
    char stringWithoutSpaces[100];
    strcpy(stringWithoutSpaces, inputString);
    removeSpaces(stringWithoutSpaces);
    printf("String without spaces: %s\n", stringWithoutSpaces);

    printf("\nThank you for participating in the string manipulation adventure!\n");
    return 0;
}

void reverseString(char str[]) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

void toUpperCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char) str[i]);
    }
}

int countVowels(char str[]) {
    int count = 0;
    char vowels[] = "aeiouAEIOU";
    for (int i = 0; str[i]; i++) {
        if (strchr(vowels, str[i])) {
            count++;
        }
    }
    return count;
}

void removeSpaces(char str[]) {
    int n = strlen(str);
    int j = 0;

    for (int i = 0; i < n; i++) {
        if (str[i] != ' ') {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}