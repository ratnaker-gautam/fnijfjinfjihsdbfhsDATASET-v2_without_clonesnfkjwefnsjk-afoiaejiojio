//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    char* current_word = strtok(str, " ");
    while (current_word!= NULL) {
        count++;
        current_word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of characters in a string
int count_characters(char* str) {
    int count = 0;
    while (*str!= '\0') {
        count++;
        str++;
    }
    return count;
}

// Function to count the number of sentences in a string
int count_sentences(char* str) {
    int count = 0;
    char* current_sentence = strtok(str, ".");
    while (current_sentence!= NULL) {
        count++;
        current_sentence = strtok(NULL, ".");
    }
    return count;
}

// Function to count the number of paragraphs in a string
int count_paragraphs(char* str) {
    int count = 0;
    char* current_paragraph = strtok(str, "\n");
    while (current_paragraph!= NULL) {
        count++;
        current_paragraph = strtok(NULL, "\n");
    }
    return count;
}

int main() {
    char input_string[1000];
    printf("Enter a string: ");
    fgets(input_string, 1000, stdin);

    // Remove trailing newline character from input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Count the number of words, characters, sentences, and paragraphs in the input string
    int num_words = count_words(input_string);
    int num_characters = count_characters(input_string);
    int num_sentences = count_sentences(input_string);
    int num_paragraphs = count_paragraphs(input_string);

    // Print the results
    printf("Number of words: %d\n", num_words);
    printf("Number of characters: %d\n", num_characters);
    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of paragraphs: %d\n", num_paragraphs);

    return 0;
}