//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000 // maximum length of word to check

// function to remove non-alphabetic characters and convert to lowercase
void clean_word(char *word) {
    int i, j = 0;
    for (i = 0; word[i]!= '\0'; i++) {
        if (isalpha(word[i])) {
            word[j++] = tolower(word[i]);
        }
    }
    word[j] = '\0';
}

// function to check if a word is a palindrome
int is_palindrome(char *word) {
    int i, j;
    for (i = 0, j = strlen(word) - 1; i < j; i++, j--) {
        if (word[i]!= word[j]) {
            return 0;
        }
    }
    return 1;
}

// main function
int main() {
    char word[MAX_LENGTH];

    // prompt user for input
    printf("Enter a word to check if it's a palindrome: ");
    fgets(word, MAX_LENGTH, stdin);

    // remove newline character
    word[strcspn(word, "\n")] = '\0';

    // clean word
    clean_word(word);

    // check if word is a palindrome
    if (is_palindrome(word)) {
        printf("%s is a palindrome.\n", word);
    } else {
        printf("%s is not a palindrome.\n", word);
    }

    return 0;
}