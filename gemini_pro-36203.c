//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} word_t;

word_t dictionary[MAX_WORDS];
int num_words = 0;

int main() {
    // Load the dictionary
    FILE *dictionary_file = fopen("dictionary.txt", "r");
    if (dictionary_file == NULL) {
        fprintf(stderr, "Error: Could not open dictionary file\n");
        return EXIT_FAILURE;
    }

    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, sizeof(line), dictionary_file) != NULL) {
        // Remove the newline character
        line[strcspn(line, "\n")] = 0;

        // Add the word to the dictionary
        strcpy(dictionary[num_words].word, line);
        dictionary[num_words].count = 0;
        num_words++;
    }

    fclose(dictionary_file);

    // Get the text to check
    char text[10000];
    printf("Enter the text to check: ");
    fgets(text, sizeof(text), stdin);

    // Remove all punctuation and convert to lowercase
    for (int i = 0; i < strlen(text); i++) {
        if (!isalpha(text[i])) {
            text[i] = ' ';
        } else {
            text[i] = tolower(text[i]);
        }
    }

    // Split the text into words
    char *words[1000];
    int num_words_in_text = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        words[num_words_in_text] = word;
        num_words_in_text++;
        word = strtok(NULL, " ");
    }

    // Check each word in the text
    for (int i = 0; i < num_words_in_text; i++) {
        int found = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], dictionary[j].word) == 0) {
                dictionary[j].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("The word \"%s\" is not in the dictionary\n", words[i]);
        }
    }

    // Print the misspelled words
    printf("The following words are misspelled:\n");
    for (int i = 0; i < num_words; i++) {
        if (dictionary[i].count == 0) {
            printf(" - %s\n", dictionary[i].word);
        }
    }

    return EXIT_SUCCESS;
}