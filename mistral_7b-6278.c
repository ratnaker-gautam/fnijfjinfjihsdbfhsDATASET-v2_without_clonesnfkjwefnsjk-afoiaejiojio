//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LENGTH 50

// Function to check if a word is in the dictionary
int is_word_valid(char word[WORD_LENGTH]) {
    static char dictionary[MAX_WORDS][WORD_LENGTH];
    static int num_words = 0;
    char *word_ptr = strdup(word);

    // Add the word to the dictionary if it's not already in there
    if (num_words < MAX_WORDS && strcmp(word, dictionary[num_words]) == 0) {
        free(word_ptr);
        return 1;
    }

    // Search for the word in the dictionary
    for (int i = 0; i < num_words; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            free(word_ptr);
            return 1;
        }
    }

    // If the word is not in the dictionary, add it and return an error
    strcpy(dictionary[num_words++], word_ptr);
    free(word_ptr);
    return -1;
}

// Function to check the spelling of a sentence
void check_sentence(char sentence[100]) {
    char *token = strtok(sentence, " .,!");
    int num_words = 0;
    int num_errors = 0;

    while (token != NULL) {
        char word[WORD_LENGTH];
        strncpy(word, token, WORD_LENGTH);
        word[WORD_LENGTH - 1] = '\0';

        int result = is_word_valid(word);
        if (result < 0) {
            printf("Error: %s is not a valid word.\n", word);
            num_errors++;
        }

        token = strtok(NULL, " .,!");
        num_words++;
    }

    printf("Checking %d words in the sentence.\n", num_words);
    if (num_errors == 0) {
        printf("No spelling errors found.\n");
    } else {
        printf("%d spelling errors found.\n", num_errors);
    }
}

int main() {
    char sentence[100] = "Roses are red, violets are blue, but love knows no spelling.";

    check_sentence(sentence);

    return 0;
}