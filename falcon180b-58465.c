//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: lively
/* ============================================================== */
/*                       Palindrome Checker                            */
/* -------------------------------------------------------------- */
/* This program checks whether a given string is a palindrome or not. */
/* A palindrome is a string that reads the same backward as forward. */
/* ============================================================== */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str); // function prototype

int main() {
    char input[MAX_LENGTH]; // input string

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin); // read input string

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n"); // print message if palindrome
    } else {
        printf("The string is not a palindrome.\n"); // print message if not palindrome
    }

    return 0; // exit program
}

// function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i, j, len;
    char cleanStr[MAX_LENGTH]; // cleaned string without spaces and special characters

    // clean input string
    len = strlen(str);
    i = 0;
    j = 0;
    while (i < len) {
        if (isalnum(str[i])) {
            cleanStr[j] = tolower(str[i]); // convert to lowercase
            j++;
        }
        i++;
    }
    cleanStr[j] = '\0'; // add null terminator

    // check if cleaned string is a palindrome
    i = 0;
    j = strlen(cleanStr) - 1;
    while (i < j) {
        if (cleanStr[i]!= cleanStr[j]) {
            return 0; // not a palindrome
        }
        i++;
        j--;
    }

    return 1; // palindrome
}

/* ============================================================== */
/* ============================================================== */
/* ============================================================== */
/* ============================================================== */
/* ============================================================== */
/* ============================================================== */
/* ============================================================== */
/* ============================================================== */
/* ============================================================== */