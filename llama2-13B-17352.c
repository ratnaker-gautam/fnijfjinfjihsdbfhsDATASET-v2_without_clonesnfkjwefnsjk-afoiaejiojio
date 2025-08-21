//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to generate a random word
void generate_word(char *word) {
    int i, j;
    for (i = 0; i < 5; i++) {
        word[i] = 'a' + (rand() % 26);
    }
    word[5] = '\0';
}

// Function to generate a random sentence
void generate_sentence(char *sentence) {
    int i, j;
    for (i = 0; i < 10; i++) {
        sentence[i] = 'a' + (rand() % 26);
    }
    sentence[10] = '.';
    for (j = 11; j < 15; j++) {
        sentence[j] = 'a' + (rand() % 26);
    }
    sentence[15] = '\0';
}

int main() {
    char word[MAX_LENGTH];
    char sentence[MAX_LENGTH];

    // Generate a random word
    generate_word(word);
    printf("Random word: %s\n", word);

    // Generate a random sentence
    generate_sentence(sentence);
    printf("Random sentence: %s\n", sentence);

    // Reverse the sentence
    reverse_string(sentence);
    printf("Reversed sentence: %s\n", sentence);

    // Replace all vowels with the letter 'x'
    replace_vowels(sentence);
    printf("Vowel-less sentence: %s\n", sentence);

    // Check if the sentence is a palindrome
    is_palindrome(sentence);
    printf("Palindrome: %s\n", sentence);

    return 0;
}

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to replace all vowels with the letter 'x'
void replace_vowels(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            str[i] = 'x';
        }
    }
}

// Function to check if the sentence is a palindrome
int is_palindrome(char *str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }
    return 1;
}