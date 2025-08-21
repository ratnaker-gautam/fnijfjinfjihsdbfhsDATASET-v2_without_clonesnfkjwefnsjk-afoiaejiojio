//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is a space
int is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

// Function to check if a character is a digit
int is_digit(char c) {
    return c >= '0' && c <= '9';
}

// Function to check if a character is a letter
int is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Function to check if a character is a punctuation mark
int is_punctuation(char c) {
    return c == '.' || c == ',' || c == '?' || c == '!';
}

// Function to check if a character is a symbol
int is_symbol(char c) {
    return c == '#' || c == '$' || c == '%' || c == '^' || c == '&';
}

// Function to check if a character is a special character
int is_special(char c) {
    return c == '@' || c == '~' || c == '`' || c == '+' || c == '-';
}

// Function to check if a character is a valid character
int is_valid(char c) {
    return is_space(c) || is_digit(c) || is_letter(c) || is_punctuation(c) || is_symbol(c) || is_special(c);
}

// Function to convert a character to lowercase
char to_lowercase(char c) {
    return c >= 'A' && c <= 'Z' ? c + 'a' - 'A' : c;
}

// Function to convert a character to uppercase
char to_uppercase(char c) {
    return c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c;
}

// Function to check if two characters are the same
int is_same(char c1, char c2) {
    return to_lowercase(c1) == to_lowercase(c2);
}

// Function to check if two characters are different
int is_different(char c1, char c2) {
    return !is_same(c1, c2);
}

// Function to check if a character is a vowel
int is_vowel(char c) {
    return is_same(c, 'a') || is_same(c, 'e') || is_same(c, 'i') || is_same(c, 'o') || is_same(c, 'u');
}

// Function to check if a character is a consonant
int is_consonant(char c) {
    return !is_vowel(c);
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int len = strlen(str);
    int i, j;
    for (i = 0, j = len - 1; i < j; i++, j--) {
        if (is_different(str[i], str[j])) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string is a pangram
int is_pangram(char *str) {
    int len = strlen(str);
    int i;
    for (i = 0; i < len; i++) {
        if (is_vowel(str[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a string is a syllable
int is_syllable(char *str) {
    int len = strlen(str);
    int count = 0;
    int i;
    for (i = 0; i < len; i++) {
        if (is_vowel(str[i])) {
            count++;
        }
    }
    return count >= 2;
}

// Function to check if a string is a word
int is_word(char *str) {
    int len = strlen(str);
    int i;
    for (i = 0; i < len; i++) {
        if (is_valid(str[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a string is a sentence
int is_sentence(char *str) {
    int len = strlen(str);
    int i;
    for (i = 0; i < len; i++) {
        if (is_punctuation(str[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a string is a paragraph
int is_paragraph(char *str) {
    int len = strlen(str);
    int i;
    for (i = 0; i < len; i++) {
        if (is_special(str[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a string is a text
int is_text(char *str) {
    int len = strlen(str);
    int i;
    for (i = 0; i < len; i++) {
        if (is_valid(str[i])) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char str[100];
    printf("Enter a string: ");
    fgets(str, 100, stdin);
    if (is_palindrome(str)) {
        printf("Palindrome\n");
    }
    if (is_pangram(str)) {
        printf("Pangram\n");
    }
    if (is_syllable(str)) {
        printf("Syllable\n");
    }
    if (is_word(str)) {
        printf("Word\n");
    }
    if (is_sentence(str)) {
        printf("Sentence\n");
    }
    if (is_paragraph(str)) {
        printf("Paragraph\n");
    }
    if (is_text(str)) {
        printf("Text\n");
    }
    return 0;
}