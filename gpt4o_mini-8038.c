//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 512
#define MAX_OUTPUT 1024

// Function to translate a single word to cat language
void translate_word(char *input_word, char *output_word) {
    int length = strlen(input_word);
    int j = 0;

    for (int i = 0; i < length; i++) {
        char c = input_word[i];
        // Translate vowels
        if (tolower(c) == 'a') {
            output_word[j++] = 'a'; output_word[j++] = 'a'; // elongate 'a'
        } else if (tolower(c) == 'e') {
            output_word[j++] = 'e'; output_word[j++] = 'e'; // elongate 'e'
        } else if (tolower(c) == 'i') {
            output_word[j++] = 'i'; output_word[j++] = 'i'; // elongate 'i'
        } else if (tolower(c) == 'o') {
            output_word[j++] = 'o'; output_word[j++] = 'o'; // elongate 'o'
        } else if (tolower(c) == 'u') {
            output_word[j++] = 'u'; output_word[j++] = 'u'; // elongate 'u'
        } else {
            output_word[j++] = c; // leave consonants unchanged
        }
    }

    // Append "meow" to the end based on some condition (e.g., length of word)
    if (length > 3) {
        strcat(output_word, " meow");
    } else {
        strcat(output_word, " purr");
    }
}

// Function to translate entire sentence to cat language
void translate_sentence(char *input_sentence, char *output_sentence) {
    char *word;
    char temp_output[MAX_OUTPUT];

    output_sentence[0] = '\0'; // Initialize the output string

    word = strtok(input_sentence, " ");
    while (word != NULL) {
        translate_word(word, temp_output);
        strcat(output_sentence, temp_output);
        strcat(output_sentence, " "); // Add space between words
        word = strtok(NULL, " "); // Get next word
    }
}

// Main function
int main() {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence in English (max %d characters):\n", MAX_INPUT - 1);

    // Get input from the user
    fgets(input, MAX_INPUT, stdin);
    // Remove newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Translate the sentence
    translate_sentence(input, output);
    
    // Display the translated sentence
    printf("Translated to Cat Language: \n%s\n", output);

    return 0;
}