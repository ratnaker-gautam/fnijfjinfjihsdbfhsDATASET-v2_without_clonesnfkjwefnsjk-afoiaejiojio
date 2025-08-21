//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10

typedef struct Word {
    char *word;
    struct Word *next;
} Word;

Word *word_list = NULL;

void add_word(char *word) {
    Word *new_word = malloc(sizeof(Word));
    new_word->word = strdup(word);
    new_word->next = NULL;

    if (word_list == NULL) {
        word_list = new_word;
    } else {
        word_list->next = new_word;
        word_list = new_word;
    }
}

int main() {
    char message[1024];
    char *words[MAX_WORDS];
    int num_words = 0;

    printf("Enter a message: ");
    fgets(message, 1024, stdin);

    // Extract words from the message
    words[num_words++] = strtok(message, " ");
    while ((words[num_words++] = strtok(NULL, " ")) != NULL) {}

    // Check if any words are spam
    for (int i = 0; i < num_words; i++) {
        if (word_list) {
            Word *current = word_list;
            while (current) {
                if (strcmp(words[i], current->word) == 0) {
                    printf("Warning: The word '%s' is considered spam.\n", words[i]);
                    break;
                }
                current = current->next;
            }
        }
    }

    return 0;
}