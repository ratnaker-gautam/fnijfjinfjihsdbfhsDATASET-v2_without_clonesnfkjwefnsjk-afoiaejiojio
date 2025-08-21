//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000

// Function to check if a character is a letter or a space
int is_letter_or_space(char c) {
    return (isalpha(c) || isspace(c));
}

// Function to check if a sentence is valid
int is_valid_sentence(char* sentence, int length) {
    int i = 0;
    while (i < length) {
        if (!is_letter_or_space(sentence[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to count the number of words in a sentence
int count_words(char* sentence, int length) {
    int count = 0;
    int i = 0;
    while (i < length) {
        if (isspace(sentence[i])) {
            count++;
        }
        i++;
    }
    return count;
}

// Function to translate a sentence into alien language
void translate_sentence(char* sentence, int length) {
    int i = 0;
    while (i < length) {
        if (isalpha(sentence[i])) {
            sentence[i] = tolower(sentence[i]) + 'a' - 'a';
        }
        i++;
    }
}

// Function to read a sentence from the user
void read_sentence(char* sentence, int max_length) {
    printf("Enter a sentence (maximum %d characters): ", max_length);
    fgets(sentence, max_length, stdin);
    sentence[strcspn(sentence, "\n")] = '\0'; // Remove newline character
}

// Function to print a sentence
void print_sentence(char* sentence, int length) {
    printf("%s\n", sentence);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;

    // Prompt the user to enter a sentence
    read_sentence(sentence, MAX_SENTENCE_LENGTH);

    // Check if the sentence is valid
    if (!is_valid_sentence(sentence, strlen(sentence))) {
        printf("Error: Invalid sentence.\n");
        return 1;
    }

    // Count the number of words in the sentence
    length = count_words(sentence, strlen(sentence));

    // Translate the sentence into alien language
    translate_sentence(sentence, length);

    // Print the translated sentence
    printf("Translated sentence: ");
    print_sentence(sentence, length);

    return 0;
}