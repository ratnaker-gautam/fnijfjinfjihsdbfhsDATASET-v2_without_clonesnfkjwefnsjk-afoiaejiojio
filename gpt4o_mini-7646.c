//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function prototypes
void displayGratitude(const char *message);
void copyString(const char *source, char *destination);
void concatenateStrings(const char *s1, const char *s2, char *result);
void reverseString(char *str);
int findStringLength(const char *str);

int main() {
    char source[100];
    char destination[100];
    char additional[100];
    char concatenated[200];
    char reversed[100];

    // Asking for user input
    displayGratitude("Welcome! Please enter a string you'd like to manipulate:");
    fgets(source, sizeof(source), stdin);
    source[strcspn(source, "\n")] = '\0'; // Remove newline character

    // Copying string
    copyString(source, destination);
    displayGratitude("Here is the copied string:");
    printf("%s\n\n", destination);

    // Asking for another string for concatenation
    displayGratitude("Please enter another string to concatenate:");
    fgets(additional, sizeof(additional), stdin);
    additional[strcspn(additional, "\n")] = '\0'; // Remove newline character

    // Concatenating strings
    concatenateStrings(source, additional, concatenated);
    displayGratitude("Here is the concatenated string:");
    printf("%s\n\n", concatenated);

    // Reversing the original string
    copyString(source, reversed);
    reverseString(reversed);
    displayGratitude("Here is the reversed string:");
    printf("%s\n\n", reversed);

    // Finding the length of the original string
    int length = findStringLength(source);
    displayGratitude("Here is the length of your original string:");
    printf("%d\n", length);

    // Thanking the user
    displayGratitude("Thank you for participating in this string manipulation journey!");
    return 0;
}

// Function to display gratitude message
void displayGratitude(const char *message) {
    printf("🙏 %s 🙏\n", message);
}

// Function to copy one string to another
void copyString(const char *source, char *destination) {
    strcpy(destination, source);
}

// Function to concatenate two strings
void concatenateStrings(const char *s1, const char *s2, char *result) {
    strcpy(result, s1);
    strcat(result, s2);
}

// Function to reverse a string
void reverseString(char *str) {
    int length = findStringLength(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to find the length of a string
int findStringLength(const char *str) {
    return strlen(str);
}