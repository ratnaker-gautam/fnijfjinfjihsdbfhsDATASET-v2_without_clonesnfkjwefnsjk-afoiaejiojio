//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

// Function to check if a sentence is a palindrome
int is_palindrome(char sentence[]) {
    int i, j;
    int length = strlen(sentence);
    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (tolower(sentence[i])!= tolower(sentence[j])) {
            return 0;
        }
    }
    return 1;
}

// Function to remove non-alphabetic characters from a sentence
void remove_non_alpha(char sentence[]) {
    int i, j;
    int length = strlen(sentence);
    for (i = 0, j = 0; i < length; i++) {
        if (isalpha(sentence[i])) {
            sentence[j++] = tolower(sentence[i]);
        }
    }
    sentence[j] = '\0';
}

// Function to check if a word is a palindrome
int is_palindrome_word(char word[]) {
    int i, j;
    int length = strlen(word);
    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (tolower(word[i])!= tolower(word[j])) {
            return 0;
        }
    }
    return 1;
}

// Function to remove non-alphabetic characters from a word
void remove_non_alpha_word(char word[]) {
    int i, j;
    int length = strlen(word);
    for (i = 0, j = 0; i < length; i++) {
        if (isalpha(word[i])) {
            word[j++] = tolower(word[i]);
        }
    }
    word[j] = '\0';
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    remove_non_alpha(sentence);

    if (is_palindrome(sentence)) {
        printf("The sentence is a palindrome.\n");
    } else {
        printf("The sentence is not a palindrome.\n");
    }

    printf("Enter a word: ");
    fgets(word, MAX_WORD_LENGTH, stdin);
    remove_non_alpha_word(word);

    if (is_palindrome_word(word)) {
        printf("The word is a palindrome.\n");
    } else {
        printf("The word is not a palindrome.\n");
    }

    return 0;
}