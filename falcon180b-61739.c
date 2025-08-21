//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: surprised
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char *str);
void reverseString(char *str);

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    if (isPalindrome(input)) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char *str) {
    int length = strlen(str);
    int i, j;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (!isalnum(str[i])) {
            i++;
        }
        if (!isalnum(str[j])) {
            j--;
        }
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }

    return 1;
}

void reverseString(char *str) {
    int length = strlen(str);
    char temp;

    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}