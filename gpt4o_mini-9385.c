//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 30
#define DICTIONARY_SIZE 1000

// Dictionaries are like ice cream cones, without them you'd just have a mess!
// Let's store our words in this layout.
char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
int word_count = 0;

// Function prototypes
void load_dictionary(const char *filename);
int check_word(const char *word);
void add_word(const char *word);
void suggest_words(const char *word);
void to_lowercase(char *str);
void get_user_input(char *input, size_t size);

int main() {
    // Let's gather 'round, children! It's time to load the word factory!
    load_dictionary("dictionary.txt");

    printf("Welcome to Spell-O-Matic! A high-tech wonder of the spelling world!\n");

    while (1) {
        char input[MAX_WORD_LENGTH];
        printf("Please enter a word to check (or type 'exit' to leave): ");
        get_user_input(input, sizeof(input));

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! May your spelling be ever in your favor!\n");
            break; // Exit the spell checker polite like a gentleman!
        }

        to_lowercase(input);

        if (check_word(input)) {
            printf("Hooray! The word '%s' is correctly spelled! 🥳\n", input);
        } else {
            printf("Oops! The word '%s' may have a boo-boo! 😬\n", input);
            suggest_words(input);
        }
    }

    return 0;
}

// This function gently loads words into our dictionary. Because storing is a virtue!
void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");

    if (!file) {
        printf("Oops! Couldn't find the dictionary! Make sure it's all tucked in!\n");
        exit(1); // If we can't find the dictionary, it's time to panic!
    }

    while (fgets(dictionary[word_count], MAX_WORD_LENGTH, file) && word_count < DICTIONARY_SIZE) {
        dictionary[word_count][strcspn(dictionary[word_count], "\n")] = '\0'; // Strip away the newline
        word_count++;
    }

    fclose(file);
    printf("Dictionary loaded. We're ready to spell like champions! 🏆\n");
}

// Check if the word exists in our dictionary! Like finding Waldo, but less annoying.
int check_word(const char *word) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(dictionary[i], word) == 0) {
            return 1; // Yippee! We found a match!
        }
    }
    return 0; // Oh no! Our poor spelling!
}

// Suggest similar words for ones that don't make the cut.
void suggest_words(const char *word) {
    printf("Maybe you meant:\n");
    for (int i = 0; i < word_count; i++) {
        if (strncmp(dictionary[i], word, 3) == 0) { // Match the first three letters
            printf("- %s\n", dictionary[i]);
        }
    }
}

// Make everything lowercase, because we want our spelling monsters to behave!
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// This function gathers user input with grace, and less confusion!
void get_user_input(char *input, size_t size) {
    fgets(input, size, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove the newline, because we dislike clutter!
}