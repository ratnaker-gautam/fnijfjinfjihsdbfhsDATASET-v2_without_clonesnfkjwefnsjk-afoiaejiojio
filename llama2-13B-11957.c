//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 42

void spell_check(char* word);

int main() {
    char word[MAX_LENGTH];
    int correct = 0;

    printf("Welcome to the Spell Checker!\n");

    // Generate a random word for the user to spell
    srand(time(NULL));
    int word_length = rand() % MAX_LENGTH + 1;
    for (int i = 0; i < word_length; i++) {
        word[i] = 'a' + (rand() % 26);
    }
    word[word_length] = '\0';

    // Prompt the user to spell the word
    printf("Please spell the word: %s\n", word);

    // Call the spell check function
    spell_check(word);

    // Check if the user spelled the word correctly
    correct = strcmp(word, word) == 0;

    if (correct) {
        printf("Correct! The word was %s\n", word);
    } else {
        printf("Incorrect. The word was %s\n", word);
    }

    return 0;
}

void spell_check(char* word) {
    int i, j;
    int correct = 0;
    char temp[MAX_LENGTH];

    // Initialize the magic number
    srand(MAGIC_NUMBER);

    // Iterate through each letter of the word
    for (i = 0; i < strlen(word); i++) {
        // Check if the letter is correct
        if (word[i] == 'a' + (rand() % 26)) {
            correct++;
        }

        // If the letter is incorrect, swap it with a random letter
        else {
            j = rand() % strlen(word);
            temp[i] = word[j];
            word[j] = word[i];
            word[i] = temp[i];
        }
    }

    // If all the letters are correct, print a success message
    if (correct == strlen(word)) {
        printf("Success! The word was %s\n", word);
    } else {
        printf("Failed. The word was %s\n", word);
    }
}