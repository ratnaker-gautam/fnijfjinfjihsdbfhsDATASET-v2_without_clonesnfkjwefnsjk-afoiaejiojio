//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

typedef struct _word_node {
    char *word;
    int count;
    struct _word_node *next;
} word_node;

word_node *head = NULL;

void add_word(char *word) {
    word_node *new_node = malloc(sizeof(word_node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        word_node *current = head;
        while (current->next != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->count++;
                free(new_node);
                return;
            }
            current = current->next;
        }

        if (strcmp(current->word, word) == 0) {
            current->count++;
            free(new_node);
            return;
        }

        current->next = new_node;
    }
}

void print_words() {
    word_node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <text file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *word = strtok(buffer, " \t\n");
        while (word != NULL) {
            add_word(word);
            word = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    print_words();

    return 0;
}