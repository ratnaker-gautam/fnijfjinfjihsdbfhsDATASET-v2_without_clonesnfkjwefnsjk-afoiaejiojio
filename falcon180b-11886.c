//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

/* Function to remove non-alphanumeric characters and convert to lowercase */
void cleanString(char* str) {
    int i = 0;
    while (*(str + i)!= '\0') {
        if (isalnum(*(str + i))) {
            *(str + i) = tolower(*(str + i));
        } else {
            *(str + i) = '\0';
        }
        i++;
    }
}

/* Function to check if a string is a palindrome */
int isPalindrome(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        if (*(str + i)!= *(str + j)) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

/* Function to reverse a string */
void reverseString(char* str) {
    int i = 0, j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = *(str + i);
        *(str + i) = *(str + j);
        *(str + j) = temp;
        i++;
        j--;
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    /* Clean the input string */
    cleanString(input);

    if (isPalindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    /* Reverse the input string */
    reverseString(input);
    printf("The reverse of the input string is: %s\n", input);

    return 0;
}