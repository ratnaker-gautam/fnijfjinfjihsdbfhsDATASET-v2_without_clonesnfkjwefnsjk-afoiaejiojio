//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LINE 1000

int is_palindrome(char* str);
void reverse_string(char* str);

int main(int argc, char* argv[]) {
    char line[MAX_LINE];
    char reversed[MAX_LINE];

    printf("Enter a line of text to check for palindromes: ");
    fgets(line, MAX_LINE, stdin);

    if (is_palindrome(line)) {
        printf("Palindrome found!\n");
        printf("Reversed string: %s\n", reversed);
    } else {
        printf("No palindrome found.\n");
    }

    return 0;
}

int is_palindrome(char* str) {
    int length = strlen(str);
    char reversed[MAX_LINE];
    int i, j;

    for (i = 0; i < length; i++) {
        str[i] = tolower(str[i]);
    }

    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }

    return 1;
}

void reverse_string(char* str) {
    int length = strlen(str);
    char reversed[MAX_LINE];
    int i, j;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        reversed[i] = str[j];
        reversed[j] = str[i];
    }

    reversed[length] = '\0';
    strcpy(str, reversed);
}