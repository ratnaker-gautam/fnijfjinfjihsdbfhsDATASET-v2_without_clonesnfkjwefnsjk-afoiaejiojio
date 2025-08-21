//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MEMORY_CAPACITY 100
#define MEMORY_GLIMPSE 5

typedef struct memory_node {
    char *word;
    size_t index;
    struct memory_node *prev, *next;
} memory_node_t;

memory_node_t *memory_pool[MEMORY_CAPACITY];
size_t memory_index = 0;

void init_memory() {
    for (size_t i = 0; i < MEMORY_CAPACITY; i++) {
        memory_pool[i] = NULL;
    }
}

void add_word(char *word) {
    memory_node_t *node = malloc(sizeof(memory_node_t));
    node->word = word;
    node->index = memory_index++;
    node->prev = NULL;
    node->next = memory_pool[memory_index - 1];
    if (memory_pool[memory_index - 1] == NULL) {
        memory_pool[memory_index - 1] = node;
    } else {
        memory_pool[memory_index - 1]->next = node;
    }
    memory_pool[memory_index - 1] = node;
}

char *get_word() {
    if (memory_index == 0) {
        return NULL;
    }
    char *word = memory_pool[memory_index - 1]->word;
    memory_pool[memory_index - 1]->prev->next = NULL;
    memory_pool[memory_index - 1] = memory_pool[memory_index - 1]->prev;
    memory_index--;
    return word;
}

void print_memory() {
    for (size_t i = 0; i < memory_index; i++) {
        printf("%d: %s\n", i, memory_pool[i]->word);
    }
}

int main() {
    srand(time(NULL));

    init_memory();

    for (size_t i = 0; i < 10; i++) {
        char *word = malloc(sizeof(char) * (rand() % 10 + 1));
        add_word(word);
    }

    print_memory();

    for (size_t i = 0; i < 10; i++) {
        char *word = get_word();
        printf("%d: %s\n", i, word);
    }

    return 0;
}