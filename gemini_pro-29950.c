//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function to translate a single word from Alien to English
char *alien_to_english(char *alien_word) {
    // Allocate memory for the translated word
    char *english_word = malloc(strlen(alien_word) + 1);

    // Translate each character of the alien word
    for (int i = 0; i < strlen(alien_word); i++) {
        switch (alien_word[i]) {
            case 'a':
                english_word[i] = 'f';
                break;
            case 'b':
                english_word[i] = 'i';
                break;
            case 'c':
                english_word[i] = 't';
                break;
            case 'd':
                english_word[i] = 'o';
                break;
            case 'e':
                english_word[i] = 'm';
                break;
            case 'f':
                english_word[i] = 'a';
                break;
            case 'g':
                english_word[i] = 'n';
                break;
            case 'h':
                english_word[i] = 'p';
                break;
            case 'i':
                english_word[i] = 'b';
                break;
            case 'j':
                english_word[i] = 's';
                break;
            case 'k':
                english_word[i] = 'k';
                break;
            case 'l':
                english_word[i] = 'd';
                break;
            case 'm':
                english_word[i] = 'e';
                break;
            case 'n':
                english_word[i] = 'g';
                break;
            case 'o':
                english_word[i] = 'u';
                break;
            case 'p':
                english_word[i] = 'h';
                break;
            case 'q':
                english_word[i] = 'y';
                break;
            case 'r':
                english_word[i] = 'j';
                break;
            case 's':
                english_word[i] = 'w';
                break;
            case 't':
                english_word[i] = 'c';
                break;
            case 'u':
                english_word[i] = 'o';
                break;
            case 'v':
                english_word[i] = 'l';
                break;
            case 'w':
                english_word[i] = 'x';
                break;
            case 'x':
                english_word[i] = 'v';
                break;
            case 'y':
                english_word[i] = 'q';
                break;
            case 'z':
                english_word[i] = 'z';
                break;
            default:
                english_word[i] = alien_word[i];
                break;
        }
    }

    // Terminate the translated word with a null character
    english_word[strlen(alien_word)] = '\0';

    // Return the translated word
    return english_word;
}

// Function to translate a sentence from Alien to English
char *alien_to_english_sentence(char *alien_sentence) {
    // Allocate memory for the translated sentence
    char *english_sentence = malloc(strlen(alien_sentence) + 1);

    // Tokenize the alien sentence into individual words
    char *token = strtok(alien_sentence, " ");

    // Translate each word in the alien sentence
    while (token != NULL) {
        char *translated_word = alien_to_english(token);
        strcat(english_sentence, translated_word);
        strcat(english_sentence, " ");
        token = strtok(NULL, " ");
    }

    // Terminate the translated sentence with a null character
    english_sentence[strlen(alien_sentence)] = '\0';

    // Return the translated sentence
    return english_sentence;
}

// Main function
int main() {
    // Get the alien word or sentence to be translated
    char alien_input[100];
    printf("Enter the Alien word or sentence to be translated: ");
    scanf("%s", alien_input);

    // Translate the alien word or sentence to English
    char *english_output;
    if (strchr(alien_input, ' ') != NULL) {
        english_output = alien_to_english_sentence(alien_input);
    } else {
        english_output = alien_to_english(alien_input);
    }

    // Print the translated word or sentence
    printf("The translation in English is: %s\n", english_output);

    // Free the allocated memory
    free(english_output);

    return 0;
}