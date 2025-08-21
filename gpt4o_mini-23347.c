//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to clean the string by removing non-alphanumeric characters and converting to lowercase
void cleanString(char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Enter thy string, dear friend, a tale to be told:\n");
    fgets(input, sizeof(input), stdin);

    // Clean the input string of unwanted characters
    cleanString(input, cleaned);

    // Dearest youth, I ask thee thus: do we uncover a palindrome?
    if (isPalindrome(cleaned)) {
        printf("Oh sweet Juliet, thy words dost echo in time, \n");
        printf("For thou art a palindrome, a rhyme sublime!\n");
    } else {
        printf("Alas! Romeo's heart doth break, for no palindrome breaks!\n");
        printf("Therein lies a tale that cannot match our fate.\n");
    }

    printf("In yonder dusk, may our dialogue be sweet,\n");
    printf("And though thy word be not a palindrome, our spirits meet.\n");

    return 0;
}