//Falcon2-11B DATASET v1.0 Category: String manipulation ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to capitalize first letter of a string
void capitalizeFirstLetter(char* str) {
    char temp[100];
    strcpy(temp, str);

    char* firstLetter = strtok(temp, " ");
    if (firstLetter!= NULL) {
        firstLetter[0] = toupper(firstLetter[0]);
    }

    strcpy(str, temp);
}

// Function to reverse a string
void reverseString(char* str) {
    char temp[100];
    strcpy(temp, str);

    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char tempChar = temp[i];
        temp[i] = temp[length - i - 1];
        temp[length - i - 1] = tempChar;
    }

    strcpy(str, temp);
}

// Function to count the number of occurrences of a substring in a string
int countSubstringOccurrences(char* str, char* substring) {
    int count = 0;
    char temp[100];
    strcpy(temp, str);

    while (strstr(temp, substring)!= NULL) {
        strcat(temp, substring);
        count++;
    }

    strcpy(str, temp);

    return count;
}

int main() {
    char str1[100] = "Hello, World!";
    char str2[100] = "aabbccddeeff";

    printf("String 1: %s\n", str1);
    capitalizeFirstLetter(str1);
    printf("Capitalized string 1: %s\n", str1);

    reverseString(str2);
    printf("Reversed string 2: %s\n", str2);

    int occurrences = countSubstringOccurrences(str1, "World");
    printf("Number of occurrences of 'World' in string 1: %d\n", occurrences);

    return 0;
}