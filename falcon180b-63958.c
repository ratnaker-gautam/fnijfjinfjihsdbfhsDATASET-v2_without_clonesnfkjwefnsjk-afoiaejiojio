//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: intelligent
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<stdbool.h>
#define MAX_LENGTH 1000

bool isPalindrome(char *str);

int main() {
    char str[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);
    if (isPalindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    return 0;
}

bool isPalindrome(char *str) {
    int i, j;
    int len = strlen(str);
    char *temp;
    temp = (char *) malloc((len + 1) * sizeof(char));
    if (temp == NULL) {
        printf("Memory error\n");
        exit(0);
    }
    for (i = 0, j = len - 1; i < j; i++, j--) {
        if (!isalnum(str[i])) {
            i++;
        }
        if (!isalnum(str[j])) {
            j--;
        }
        temp[i] = tolower(str[i]);
        temp[j] = tolower(str[j]);
    }
    temp[i] = '\0';
    j = 0;
    for (i = 0; i < len / 2; i++) {
        if (temp[i]!= temp[j]) {
            free(temp);
            return false;
        }
        j++;
    }
    free(temp);
    return true;
}