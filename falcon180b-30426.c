//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to reverse a string
void reverse_string(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

// Function to remove non-alphabetic characters from a string
void remove_non_alpha(char* str) {
    int i = 0;
    int j = 0;
    while (str[i]) {
        if (isalpha(str[i])) {
            str[j] = tolower(str[i]);
            j++;
        }
        i++;
    }
    str[j] = '\0';
}

// Function to translate English to Alien language
void translate_to_alien(char* english) {
    char vowels[] = "aeiouAEIOU";
    char alien[] = "zrmlqZRMLQ";
    int i = 0;
    char* alien_word = malloc(strlen(english) + 1);
    while (english[i]) {
        if (strchr(vowels, tolower(english[i]))) {
            alien_word[i] = alien[i % 6];
        } else {
            alien_word[i] = english[i];
        }
        i++;
    }
    alien_word[i] = '\0';
    printf("Alien: %s\n", alien_word);
}

int main() {
    char input[1000];
    while (fgets(input, sizeof(input), stdin)) {
        if (strstr(input, "translate")) {
            char* translate_word = strtok(input, " ");
            if (translate_word) {
                remove_non_alpha(translate_word);
                if (is_palindrome(translate_word)) {
                    printf("Palindrome detected!\n");
                } else {
                    printf("Translating...\n");
                    reverse_string(translate_word);
                    translate_to_alien(translate_word);
                }
            }
        }
    }
    return 0;
}