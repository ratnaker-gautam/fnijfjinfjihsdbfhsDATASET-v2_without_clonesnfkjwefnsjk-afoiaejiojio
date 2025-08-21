//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: real-life
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

int is_palindrome(char* word);

int main() {
    char input_word[MAX_WORD_LENGTH];
    char reversed_word[MAX_WORD_LENGTH];
    int is_palindrome_flag = 0;

    printf("Enter a word: ");
    fgets(input_word, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input
    input_word[strcspn(input_word, "\n")] = '\0';

    // Convert input to lowercase
    for (int i = 0; i < strlen(input_word); i++) {
        input_word[i] = tolower(input_word[i]);
    }

    // Check if input is a palindrome
    if (is_palindrome(input_word)) {
        is_palindrome_flag = 1;
    }

    // Reverse input and check if it is a palindrome
    strcpy(reversed_word, input_word);
    for (int i = strlen(reversed_word) - 1, j = 0; i >= 0; i--, j++) {
        reversed_word[j] = reversed_word[i];
    }

    if (is_palindrome(reversed_word)) {
        is_palindrome_flag = 1;
    }

    if (is_palindrome_flag) {
        printf("%s is a palindrome.\n", input_word);
    } else {
        printf("%s is not a palindrome.\n", input_word);
    }

    return 0;
}

int is_palindrome(char* word) {
    int length = strlen(word);
    for (int i = 0; i < length / 2; i++) {
        if (word[i]!= word[length - i - 1]) {
            return 0;
        }
    }
    return 1;
}