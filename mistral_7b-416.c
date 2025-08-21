//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SIZE 101

void toLower(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int checkPalindrome(char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        start++;
        end--;
    }

    return 1;
}

int main() {
    char input[MAX_SIZE];
    char romanticString[] = "Roses are red, violets are blue, my love, you are a palindrome";
    int length;

    printf("Enter a romantic string to check for palindrome: ");
    fgets(input, sizeof(input), stdin);

    toLower(input);
    length = strlen(input);

    if (length > MAX_SIZE - 1) {
        printf("Error: Input string is too long.\n");
        return 1;
    }

    input[length] = '\0';

    if (checkPalindrome(input)) {
        printf("Your romantic string is a palindrome!\n");
    } else {
        printf("Your romantic string is not a palindrome.\n");
        printf("But don't be disheartened, %s is a palindrome and so is your love for me.\n", romanticString);
    }

    return 0;
}