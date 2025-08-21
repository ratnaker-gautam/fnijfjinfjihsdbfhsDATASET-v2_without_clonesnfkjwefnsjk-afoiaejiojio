//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A function to display a greeting message
void displayGreeting(const char *name) {
    printf("Hello, %s! Thank you for using this C string manipulation program.\n", name);
}

// A function to calculate the length of a string
int stringLength(const char *str) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

// A function to copy a string to another
void stringCopy(char *dest, const char *src) {
    while ((*dest++ = *src++));
}

// A function to concatenate two strings
void stringConcat(char *dest, const char *src) {
    while (*dest) {
        dest++;
    }
    while ((*dest++ = *src++));
}

// A function to compare two strings
int stringCompare(const char *str1, const char *str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(unsigned char*)str1 - *(unsigned char*)str2;
}

// A function to convert a string to uppercase
void stringToUpper(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 'a' + 'A';
        }
    }
}

// A function to convert a string to lowercase
void stringToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] - 'A' + 'a';
        }
    }
}

// A function to reverse a string
void stringReverse(char *str) {
    int length = stringLength(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char name[50];
    char str1[100];
    char str2[100];
    
    // Greeting the user
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character
    displayGreeting(name);
    
    // Input first string
    printf("Please enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove newline character

    // Input second string
    printf("Please enter the second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = 0; // Remove newline character

    // Display the lengths
    printf("Length of the first string: %d\n", stringLength(str1));
    printf("Length of the second string: %d\n", stringLength(str2));

    // Copying strings
    char strCopy[100];
    stringCopy(strCopy, str1);
    printf("Copy of the first string: %s\n", strCopy);

    // Concatenating strings
    char concatenated[200];
    stringCopy(concatenated, str1);
    stringConcat(concatenated, str2);
    printf("Concatenated string: %s\n", concatenated);

    // Comparing strings
    int compareResult = stringCompare(str1, str2);
    if (compareResult == 0) {
        printf("The two strings are equal.\n");
    } else {
        printf("The two strings are not equal.\n");
    }

    // Converting to uppercase
    char upperStr[100];
    stringCopy(upperStr, str1);
    stringToUpper(upperStr);
    printf("First string in uppercase: %s\n", upperStr);

    // Converting to lowercase
    char lowerStr[100];
    stringCopy(lowerStr, str2);
    stringToLower(lowerStr);
    printf("Second string in lowercase: %s\n", lowerStr);

    // Reversing strings
    char reverseStr[100];
    stringCopy(reverseStr, str1);
    stringReverse(reverseStr);
    printf("First string reversed: %s\n", reverseStr);

    // Thanking the user
    printf("Thank you for using this program, %s! Have a wonderful day!\n", name);

    return 0;
}