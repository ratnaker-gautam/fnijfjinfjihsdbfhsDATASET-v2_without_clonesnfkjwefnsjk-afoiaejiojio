//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

int isPalindrome(char *str);
int isPalindromeIgnoreCase(char *str);

int main() {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, stdin)!= NULL) {
        char word[MAX_WORD_LEN];
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LEN) {
                printf("Error: Word '%s' is too long.\n", token);
            } else if (isPalindrome(token)) {
                printf("Palindrome: %s\n", token);
            } else if (isPalindromeIgnoreCase(token)) {
                printf("Case-insensitive palindrome: %s\n", token);
            } else {
                printf("Not a palindrome: %s\n", token);
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }
    return 0;
}

int isPalindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i]!= str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

int isPalindromeIgnoreCase(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i])!= tolower(str[len - i - 1])) {
            return 0;
        }
    }
    return 1;
}