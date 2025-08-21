//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct WordNode {
    char *word;
    int count;
    struct WordNode *next;
} WordNode;

WordNode *head = NULL;
WordNode *tail = NULL;

void insert_word(char *word) {
    WordNode *new_node = malloc(sizeof(WordNode));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
        tail = new_node;
    } else {
        WordNode *current = head;
        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->count++;
                free(new_node);
                return;
            }
            current = current->next;
        }
        tail->next = new_node;
        tail = new_node;
    }
}

void print_words() {
    WordNode *current = head;
    while (current != NULL) {
        printf("%s %d\n", current->word, current->count);
        current = current->next;
    }
}

int main() {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &len, stdin)) != -1) {
        char *word = strtok(line, " ");
        while (word != NULL) {
            insert_word(word);
            word = strtok(NULL, " ");
        }
    }

    print_words();

    return 0;
}