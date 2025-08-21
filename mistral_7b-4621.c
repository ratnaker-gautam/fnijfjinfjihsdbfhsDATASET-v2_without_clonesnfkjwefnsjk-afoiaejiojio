//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 101

void reverseString(char *str, int start, int end) {
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int isPalindrome(const char *str, int length) {
    if (length <= 1)
        return 1;

    if (tolower(str[0]) != tolower(str[length - 1]))
        return 0;

    return isPalindrome(str + 1, length - 2);
}

int main() {
    char input[MAX_LENGTH];
    int len, center;

    printf("Welcome to Palindromic Odyssey!\n");
    printf("Enter a string (maximum %d characters): ", MAX_LENGTH - 1);

    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    len = strlen(input);

    if (len > 0 && len <= MAX_LENGTH) {
        printf("The length of the input string is %d.\n", len);

        if (isPalindrome(input, len))
            printf("The given string is a palindrome!\n");
        else {
            reverseString(input, 0, len / 2);
            center = len / 2;

            printf("The reversed first half of the string is: ");
            printf("%s\n", input);
            printf("The character at the center of the input string is: %c\n", input[center]);

            if (len % 2 == 1) {
                if (tolower(input[center]) == tolower(input[center + 1]))
                    printf("The given string is a palindrome!\n");
                else
                    printf("The given string is not a palindrome.\n");
            } else {
                if (tolower(input[center - 1]) == tolower(input[center]) &&
                    tolower(input[center]) == tolower(input[center + 1]))
                    printf("The given string is a palindrome!\n");
                else
                    printf("The given string is not a palindrome.\n");
            }
        }
    } else {
        printf("Invalid input!\n");
    }

    return 0;
}