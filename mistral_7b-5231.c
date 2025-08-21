//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Word {
    char *word;
    struct Meaning *meaning;
    struct Word *next;
} Word;

typedef struct Meaning {
    char *definition;
    struct Meaning *next;
} Meaning;

Word *head = NULL;

void add_word(char *word, char *definition) {
    Word *new_word = (Word *)malloc(sizeof(Word));
    new_word->word = strdup(word);

    Meaning *new_meaning = (Meaning *)malloc(sizeof(Meaning));
    new_meaning->definition = strdup(definition);

    new_word->meaning = new_meaning;
    new_word->next = head;
    head = new_word;
}

void print_word_meaning(char *word) {
    Word *current = head;

    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            Meaning *meaning = current->meaning;
            printf("%s: %s\n", current->word, meaning->definition);
            free_meaning(meaning);
            free_word(current);
            return;
        }
        current = current->next;
    }

    printf("Word not found.\n");
}

void free_meaning(Meaning *meaning) {
    Meaning *next = meaning->next;
    free(meaning->definition);
    free(meaning);
    free_meaning(next);
}

void free_word(Word *word) {
    free(word->word);
    free_meaning(word->meaning);
    free(word);
}

int main() {
    add_word("apple", "A round fruit with a red, green, or yellow skin.");
    add_word("banana", "A long curved fruit with a yellow skin and soft white flesh.");
    add_word("computer", "An electronic device used to process data.");

    print_word_meaning("apple");
    print_word_meaning("banana");
    print_word_meaning("computer");
    print_word_meaning("orange"); // This word is not in the list

    free_word(head);

    return 0;
}