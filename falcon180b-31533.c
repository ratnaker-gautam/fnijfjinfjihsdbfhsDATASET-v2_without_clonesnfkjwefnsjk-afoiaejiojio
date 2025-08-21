//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

// Function to check if a string is palindrome
bool isPalindrome(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return false;
        }
        i++;
        j--;
    }
    return true;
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

// Function to check if a string is a pangram
bool isPangram(char* str) {
    int alphabetCount[26] = {0};
    for (int i = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            alphabetCount[tolower(str[i]) - 'a']++;
        }
    }
    for (int i = 0; i < 26; i++) {
        if (alphabetCount[i] == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    char* token = strtok(input, " ");
    while (token!= NULL) {
        if (isPalindrome(token)) {
            printf("%s is a palindrome\n", token);
        }
        if (isPangram(token)) {
            printf("%s is a pangram\n", token);
        }
        reverseString(token);
        printf("%s after reversing: %s\n", token, token);
        token = strtok(NULL, " ");
    }

    return 0;
}