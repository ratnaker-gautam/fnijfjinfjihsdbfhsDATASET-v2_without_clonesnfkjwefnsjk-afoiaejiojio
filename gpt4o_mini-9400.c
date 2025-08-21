//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

typedef struct Dictionary {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

// Function to add a word to the dictionary
int add_word(Dictionary *dict, const char *word) {
    if (dict->count >= DICTIONARY_SIZE) {
        return -1; // Dictionary full
    }
    strncpy(dict->words[dict->count], word, MAX_WORD_LENGTH - 1);
    dict->words[dict->count][MAX_WORD_LENGTH - 1] = '\0'; // Ensuring null-termination
    dict->count++;
    return 0;
}

// Recursive function to search for a word
int search_word(Dictionary *dict, const char *word, int index) {
    if (index >= dict->count) {
        return 0; // Word not found
    }
    if (strcmp(dict->words[index], word) == 0) {
        return 1; // Word found
    }
    return search_word(dict, word, index + 1); // Move to the next index
}

void display_words(Dictionary *dict) {
    printf("Words in the dictionary:\n");
    for (int i = 0; i < dict->count; i++) {
        printf("%s\n", dict->words[i]);
    }
}

void input_word(char *word) {
    printf("Enter a word: ");
    fgets(word, MAX_WORD_LENGTH, stdin);
    word[strcspn(word, "\n")] = 0; // Remove newline character
}

void menu(Dictionary *dict) {
    char word[MAX_WORD_LENGTH];
    int choice;

    while (1) {
        printf("\nDictionary Menu:\n");
        printf("1. Add word\n");
        printf("2. Search word\n");
        printf("3. Display words\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // clear newline character from buffer

        switch (choice) {
            case 1:
                input_word(word);
                if (add_word(dict, word) == 0) {
                    printf("Word '%s' added to the dictionary.\n", word);
                } else {
                    printf("Failed to add word. Dictionary is full.\n");
                }
                break;
            case 2:
                input_word(word);
                if (search_word(dict, word, 0)) {
                    printf("Word '%s' is found in the dictionary.\n", word);
                } else {
                    printf("Word '%s' is not found in the dictionary.\n", word);
                }
                break;
            case 3:
                display_words(dict);
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
}

int main() {
    Dictionary dict;
    dict.count = 0; // Initialize dictionary count

    menu(&dict); // Start the menu system
    return 0;
}