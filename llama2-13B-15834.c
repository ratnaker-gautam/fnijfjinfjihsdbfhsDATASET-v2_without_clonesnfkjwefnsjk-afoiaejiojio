//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 100
#define MAX_WORD_LENGTH 20

typedef struct word {
    char *word;
    struct word *next;
} Word;

void insert_word(Word **head_ptr, char *word) {
    Word *new_word = (Word *)malloc(sizeof(Word));
    new_word->word = word;
    new_word->next = *head_ptr;
    *head_ptr = new_word;
}

void remove_word(Word **head_ptr, char *word) {
    Word *current = *head_ptr;
    Word *prev = NULL;

    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            if (prev == NULL) {
                *head_ptr = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void check_spelling(char *text) {
    Word *head = NULL;
    Word *current = NULL;

    // Tokenize the text into individual words
    char *token = strtok(text, " ");
    while (token != NULL) {
        insert_word(&head, token);
        token = strtok(NULL, " ");
    }

    // Check each word against a list of known words
    char *known_words[] = {"the", "a", "and", "of", "in"};
    for (int i = 0; i < sizeof(known_words) / sizeof(char *); i++) {
        if (strcmp(head->word, known_words[i]) == 0) {
            printf("Correct spelling of %s\n", known_words[i]);
        } else {
            printf("Incorrect spelling of %s\n", head->word);
        }
        remove_word(&head, known_words[i]);
    }

    // Print any remaining words that were not found in the list of known words
    if (head->next != NULL) {
        printf("Remaining words: ");
        current = head->next;
        while (current != NULL) {
            printf("%s ", current->word);
            current = current->next;
        }
        printf("\n");
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    check_spelling(text);
    return 0;
}