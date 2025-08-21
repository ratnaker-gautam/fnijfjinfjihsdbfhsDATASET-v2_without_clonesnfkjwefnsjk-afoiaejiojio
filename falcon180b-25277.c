//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }
    return 1;
}

// Function to remove non-alphanumeric characters and convert to lowercase
void cleanString(char *str) {
    int i, j;
    for (i = 0, j = 0; i < strlen(str); i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

// Function to check if a line is a palindrome
int isLinePalindrome(char *line) {
    char word[MAX_WORD_LENGTH];
    int i, j, k, isPal = 1;
    for (i = 0, j = strlen(line) - 1; i < j; i++, j--) {
        if (!isalnum(line[i]) &&!isalnum(line[j])) {
            continue;
        }
        k = 0;
        while (i < j && isalnum(line[i]) && isalnum(line[j])) {
            word[k++] = tolower(line[i++]);
            word[k++] = tolower(line[j--]);
        }
        word[k] = '\0';
        if (!isPalindrome(word)) {
            isPal = 0;
            break;
        }
    }
    return isPal;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int isPalindromeLine = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        cleanString(line);
        isPalindromeLine = isLinePalindrome(line);
        if (isPalindromeLine) {
            printf("Palindrome found: %s\n", line);
        }
    }

    fclose(fp);
    return 0;
}