//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
int spell_check(const char *word, char dictionary[][MAX_WORD_LENGTH], int size);
void suggest_corrections(const char *word, char dictionary[][MAX_WORD_LENGTH], int size, int depth);
void insert_word(char dictionary[][MAX_WORD_LENGTH], char *word, int *size);
void to_lower_case(char *word);

int main() {
    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int dict_size = load_dictionary("dictionary.txt", dictionary);

    if (dict_size == -1) {
        fprintf(stderr, "Error loading dictionary.\n");
        return 1;
    }

    char input[MAX_WORD_LENGTH];

    printf("Enter a word to check (type 'exit' to quit): ");
    while (scanf("%s", input)) {
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        to_lower_case(input);

        if (spell_check(input, dictionary, dict_size)) {
            printf("'%s' is spelled correctly.\n", input);
        } else {
            printf("'%s' is not spelled correctly.\n", input);
            printf("Did you mean:\n");
            suggest_corrections(input, dictionary, dict_size, 0);
        }
        printf("\nEnter a word to check (type 'exit' to quit): ");
    }

    return 0;
}

int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL) {
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0'; // remove newline
        count++;
        if (count >= MAX_WORDS) {
            break; // prevent overflow
        }
    }

    fclose(file);
    return count;
}

int spell_check(const char *word, char dictionary[][MAX_WORD_LENGTH], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // word found
        }
    }
    return 0; // word not found
}

void suggest_corrections(const char *word, char dictionary[][MAX_WORD_LENGTH], int size, int depth) {
    if (depth > 2) {
        return; // limit recursion to prevent too many suggestions
    }

    for (int i = 0; i < size; i++) {
        if (strlen(dictionary[i]) == strlen(word) + depth || strlen(dictionary[i]) == strlen(word) - depth) {
            if (strcmp(word, dictionary[i]) != 0) {
                printf(" - %s\n", dictionary[i]);
            }
        }
    }
    // Recursive call to suggest based on a certain difference in length or a specific edit distance
    if (depth < 2) {
        suggest_corrections(word, dictionary, size, depth + 1);
    }
}

void to_lower_case(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}