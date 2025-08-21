//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);
void reverseString(char* str);

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character

    if(isPalindrome(input)) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}

int isPalindrome(char* str) {
    int i, j;
    char reversed[MAX_LENGTH];

    reverseString(str);

    for(i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if(tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }

    return 1;
}

void reverseString(char* str) {
    int i, j;
    char temp;

    for(i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}