//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"
#define MAX_WORDS 1000

int load_dictionary(char dictionary[MAX_WORDS][MAX_WORD_LENGTH]);
int is_word_in_dictionary(const char *word, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count);
void to_lowercase(char *str);
void check_spelling(const char *input, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count);

int main() {
    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count;

    word_count = load_dictionary(dictionary);
    if (word_count < 0) {
        fprintf(stderr, "Error loading dictionary.\n");
        return EXIT_FAILURE;
    }

    char input[MAX_WORD_LENGTH * 10]; // Assuming a maximum of 10 words in the input

    printf("Enter a sentence to check spelling (type 'exit' to quit):\n");
    while (1) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        check_spelling(input, dictionary, word_count);
        printf("\nEnter another sentence or type 'exit' to quit:\n");
    }

    return EXIT_SUCCESS;
}

int load_dictionary(char dictionary[MAX_WORDS][MAX_WORD_LENGTH]) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        return -1; // File not found
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL && count < MAX_WORDS) {
        dictionary[count][strcspn(dictionary[count], "\n")] = 0; // Remove newline character
        count++;
    }

    fclose(file);
    return count; // Return the number of words loaded
}

int is_word_in_dictionary(const char *word, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

void check_spelling(const char *input, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    char word[MAX_WORD_LENGTH];
    char *token = strtok((char *)input, " ");

    printf("Misspelled words: ");
    int found_misspelling = 0;

    while (token != NULL) {
        strcpy(word, token);
        to_lowercase(word);

        if (!is_word_in_dictionary(word, dictionary, word_count)) {
            printf("%s ", token); // Print the original word
            found_misspelling = 1;
        }
        token = strtok(NULL, " ");
    }

    if (!found_misspelling) {
        printf("None. All words are spelled correctly.");
    }

    printf("\n");
}