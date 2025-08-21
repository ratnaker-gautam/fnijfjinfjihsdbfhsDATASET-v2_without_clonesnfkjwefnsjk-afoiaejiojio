//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

// Function to remove all non-alphanumeric characters from a string
void removeNonAlphanumeric(char* str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverseString(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        if (str[i]!= str[j]) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

// Function to check if two strings are anagrams
int areAnagrams(char* str1, char* str2) {
    removeNonAlphanumeric(str1);
    removeNonAlphanumeric(str2);
    reverseString(str1);
    reverseString(str2);
    if (strcmp(str1, str2) == 0) {
        return 1;
    }
    return 0;
}

int main() {
    char str1[MAX_LENGTH], str2[MAX_LENGTH];
    printf("Enter first string: ");
    fgets(str1, MAX_LENGTH, stdin);
    printf("Enter second string: ");
    fgets(str2, MAX_LENGTH, stdin);
    if (areAnagrams(str1, str2)) {
        printf("The strings are anagrams.\n");
    } else {
        printf("The strings are not anagrams.\n");
    }
    return 0;
}