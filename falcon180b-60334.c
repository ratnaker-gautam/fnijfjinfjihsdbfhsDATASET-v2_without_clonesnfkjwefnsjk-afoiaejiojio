//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: scientific
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);
void reverseString(char* str);

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    return 0;
}

int isPalindrome(char* str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;
    while (i < j) {
        if (!isalnum(str[i])) {
            i++;
        } else if (!isalnum(str[j])) {
            j--;
        } else if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        } else {
            i++;
            j--;
        }
    }
    return 1;
}

void reverseString(char* str) {
    int length = strlen(str);
    char* reversed = malloc(length + 1);
    int i = 0;
    int j = length - 1;
    while (i < j) {
        reversed[i] = tolower(str[j]);
        reversed[j] = tolower(str[i]);
        i++;
        j--;
    }
    strcpy(str, reversed);
    free(reversed);
}