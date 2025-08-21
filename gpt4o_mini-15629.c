//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum word length and dictionary size
#define MAX_WORD_LEN 100
#define DICTIONARY_SIZE 1000

// Structure to hold the details of a word and its correctness
typedef struct {
    char word[MAX_WORD_LEN];
    int is_correct;
} Word;

// Function to load the dictionary
int load_dictionary(const char *filename, Word *dictionary) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open dictionary file");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count].word, MAX_WORD_LEN, file) != NULL && count < DICTIONARY_SIZE) {
        // Remove newline character
        dictionary[count].word[strcspn(dictionary[count].word, "\n")] = 0;
        dictionary[count].is_correct = 1; // Assuming all words in the dictionary are correct
        count++;
    }

    fclose(file);
    return count;
}

// Function to check if the word is in the dictionary
int is_word_correct(const Word *dictionary, int dict_size, const char *word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return 1; // Word found, it's correct
        }
    }
    return 0; // Word not found, it's incorrect
}

// Function to prompt user for input text and spell-check each word
void spell_check(const Word *dictionary, int dict_size) {
    char input[MAX_WORD_LEN];

    printf("In the silence of the wasteland, your words are precious...\n");
    printf("Type a line of text to check (type 'exit' to quit):\n");

    while (1) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop
        }

        char *token = strtok(input, " ");
        printf("Spell check results:\n");

        while (token) {
            if (is_word_correct(dictionary, dict_size, token)) {
                printf("✔️  %s (correct)\n", token);
            } else {
                printf("❌  %s (incorrect)\n", token);
            }
            token = strtok(NULL, " ");
        }
    }
}

int main(int argc, char *argv[]) {
    // Check for the dictionary file as argument
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <dictionary_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load dictionary
    Word dictionary[DICTIONARY_SIZE];
    int dict_size = load_dictionary(argv[1], dictionary);
    if (dict_size < 0) {
        return EXIT_FAILURE; // Failed to load dictionary
    }

    // Start spell checking process
    spell_check(dictionary, dict_size);

    printf("The wasteland echoes with your words. Farewell!\n");
    return EXIT_SUCCESS;
}