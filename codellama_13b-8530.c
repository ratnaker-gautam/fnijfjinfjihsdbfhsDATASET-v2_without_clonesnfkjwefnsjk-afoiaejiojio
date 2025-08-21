//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: imaginative
// Imaginary Spell Checker Program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000

// Function to check if a word is spelled correctly
int is_correct_word(char* word) {
    // Check if word is empty
    if (strlen(word) == 0) {
        return 1;
    }

    // Check if word is a proper noun
    if (word[0] == toupper(word[0])) {
        return 1;
    }

    // Check if word is a common word
    if (strcmp(word, "the") == 0 || strcmp(word, "and") == 0 || strcmp(word, "or") == 0 || strcmp(word, "of") == 0) {
        return 1;
    }

    // Check if word is a word from a dictionary
    if (strcmp(word, "hello") == 0 || strcmp(word, "world") == 0 || strcmp(word, "goodbye") == 0) {
        return 1;
    }

    // Check if word is a number
    if (isdigit(word[0])) {
        return 1;
    }

    // Check if word is a symbol
    if (word[0] == '.' || word[0] == ',' || word[0] == ';' || word[0] == ':') {
        return 1;
    }

    // Check if word is a contraction
    if (strlen(word) > 2 && word[strlen(word) - 1] == 's' && word[strlen(word) - 2] == '\'') {
        return 1;
    }

    // Check if word is a verb
    if (word[strlen(word) - 1] == 's' || word[strlen(word) - 1] == 'd' || word[strlen(word) - 1] == 'n' || word[strlen(word) - 1] == 't') {
        return 1;
    }

    // Check if word is a noun
    if (word[strlen(word) - 1] == 'y' || word[strlen(word) - 1] == 'x' || word[strlen(word) - 1] == 'z' || word[strlen(word) - 1] == 'h') {
        return 1;
    }

    // Check if word is a adjective
    if (word[strlen(word) - 1] == 'e' || word[strlen(word) - 1] == 'a' || word[strlen(word) - 1] == 'o' || word[strlen(word) - 1] == 'i') {
        return 1;
    }

    // Check if word is a adverb
    if (word[strlen(word) - 1] == 'l' || word[strlen(word) - 1] == 'y' || word[strlen(word) - 1] == 'z' || word[strlen(word) - 1] == 'h') {
        return 1;
    }

    return 0;
}

// Function to check if a sentence is spelled correctly
int is_correct_sentence(char* sentence) {
    // Check if sentence is empty
    if (strlen(sentence) == 0) {
        return 1;
    }

    // Split sentence into words
    char* words[MAX_SENTENCE_LEN];
    int word_count = 0;
    char* token = strtok(sentence, " ");
    while (token != NULL) {
        words[word_count] = token;
        word_count++;
        token = strtok(NULL, " ");
    }

    // Check if each word is spelled correctly
    for (int i = 0; i < word_count; i++) {
        if (!is_correct_word(words[i])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    // Get sentence from user
    char sentence[MAX_SENTENCE_LEN];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LEN, stdin);

    // Check if sentence is spelled correctly
    if (is_correct_sentence(sentence)) {
        printf("The sentence is spelled correctly.\n");
    } else {
        printf("The sentence is not spelled correctly.\n");
    }

    return 0;
}