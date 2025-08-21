//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a word is a palindrome
int is_palindrome(char* word) {
    int i, j;
    for (i = 0, j = strlen(word) - 1; i < j; i++, j--) {
        if (word[i]!= word[j]) {
            return 0;
        }
    }
    return 1;
}

// Function to reverse a string
char* reverse_string(char* str) {
    int i, j, len = strlen(str);
    char* temp = malloc(len + 1);
    for (i = 0, j = len - 1; i < j; i++, j--) {
        temp[i] = str[j];
        temp[j] = str[i];
    }
    temp[len] = '\0';
    return temp;
}

// Function to check if a sentence is a palindrome
int is_palindrome_sentence(char* sentence) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        if (!is_palindrome(word)) {
            return 0;
        }
        word = strtok(NULL, " ");
    }
    return 1;
}

int main() {
    char sentence[1000];
    printf("Enter a sentence: ");
    fgets(sentence, 1000, stdin);
    if (is_palindrome_sentence(sentence)) {
        printf("The sentence is a palindrome.\n");
    } else {
        printf("The sentence is not a palindrome.\n");
    }
    return 0;
}