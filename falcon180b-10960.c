//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: secure
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int isPalindrome(char *str);
void cleanString(char *str);

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    cleanString(input);

    if (isPalindrome(input)) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}

int isPalindrome(char *str) {
    int length = strlen(str);
    int i = 0, j = length - 1;

    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
        i++;
        j--;
    }

    return 1;
}

void cleanString(char *str) {
    int i = 0, j = strlen(str) - 1;

    while (i < j) {
        if (!isalnum(str[i])) {
            i++;
        } else if (!isalnum(str[j])) {
            j--;
        } else if (tolower(str[i])!= tolower(str[j])) {
            break;
        } else {
            i++;
            j--;
        }
    }

    str[j + 1] = '\0';
}