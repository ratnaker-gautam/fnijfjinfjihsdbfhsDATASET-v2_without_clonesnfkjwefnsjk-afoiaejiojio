//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: post-apocalyptic
/*
 * Post-apocalyptic spell checking program
 *
 * This program is designed to help survivors in a post-apocalyptic world
 * check the spelling of their messages.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

int main() {
    char word[MAX_WORD_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    // Get the message from the user
    printf("Enter a message to check: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Check the spelling of each word in the message
    for (int i = 0; i < strlen(message); i++) {
        // Find the next word in the message
        int j = 0;
        while (message[i + j] != ' ' && message[i + j] != '\n') {
            word[j] = message[i + j];
            j++;
        }
        word[j] = '\0';

        // Check the spelling of the word
        if (is_spelled_correctly(word) == 0) {
            printf("The word '%s' is misspelled\n", word);
        }

        // Advance to the next word
        i += j;
    }

    return 0;
}

int is_spelled_correctly(char *word) {
    // Check if the word is a valid English word
    if (is_valid_english_word(word) == 0) {
        return 0;
    }

    // Check if the word is in the dictionary
    if (is_in_dictionary(word) == 0) {
        return 0;
    }

    return 1;
}

int is_valid_english_word(char *word) {
    // Check if the word contains only letters and spaces
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i]) && word[i] != ' ') {
            return 0;
        }
    }

    return 1;
}

int is_in_dictionary(char *word) {
    // Check if the word is in the dictionary
    FILE *fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    char dictionary_word[MAX_WORD_LENGTH];
    while (fgets(dictionary_word, MAX_WORD_LENGTH, fp) != NULL) {
        if (strcmp(word, dictionary_word) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}