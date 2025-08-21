//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int is_palindrome(char *str) {
    int i, j, len;
    char cleaned_str[MAX_LENGTH];

    len = strlen(str);

    // clean the string
    for (i = 0, j = 0; i < len; i++) {
        if (isalnum(str[i])) {
            cleaned_str[j++] = tolower(str[i]);
        }
    }

    cleaned_str[j] = '\0';

    // check if the cleaned string is a palindrome
    for (i = 0, j = strlen(cleaned_str) - 1; i < j; i++, j--) {
        if (cleaned_str[i]!= cleaned_str[j]) {
            return 0;
        }
    }

    return 1;
}

int is_palindrome_sentence(char *sentence) {
    int i, j, len;
    char cleaned_sentence[MAX_LENGTH];

    len = strlen(sentence);

    // clean the string
    for (i = 0, j = 0; i < len; i++) {
        if (isalnum(sentence[i])) {
            cleaned_sentence[j++] = tolower(sentence[i]);
        }
    }

    cleaned_sentence[j] = '\0';

    // check if the cleaned string is a palindrome
    for (i = 0, j = strlen(cleaned_sentence) - 1; i < j; i++, j--) {
        if (cleaned_sentence[i]!= cleaned_sentence[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char str[MAX_LENGTH], sentence[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    printf("Enter a sentence: ");
    fgets(sentence, MAX_LENGTH, stdin);

    if (is_palindrome(str)) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    if (is_palindrome_sentence(sentence)) {
        printf("%s is a palindrome sentence.\n", sentence);
    } else {
        printf("%s is not a palindrome sentence.\n", sentence);
    }

    return 0;
}