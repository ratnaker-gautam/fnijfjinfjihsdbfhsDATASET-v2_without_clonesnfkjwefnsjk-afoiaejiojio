//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LEN 1024
#define MIN_LEN 1

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

typedef struct {
    node_t *head;
    node_t *tail;
} list_t;

list_t *create_list(void);
void insert_word(list_t *list, char *word);
void print_list(list_t *list);
void remove_word(list_t *list, char *word);

int main(void) {
    list_t *list = create_list();

    insert_word(list, "the");
    insert_word(list, "quick");
    insert_word(list, "brown");
    insert_word(list, "fox");
    insert_word(list, "jumps");
    insert_word(list, "over");
    insert_word(list, "lazy");
    insert_word(list, "dog");

    print_list(list);

    remove_word(list, "the");
    print_list(list);

    remove_word(list, "lazy");
    print_list(list);

    return 0;
}

list_t *create_list(void) {
    list_t *list = (list_t *)calloc(1, sizeof(list_t));
    list->head = NULL;
    list->tail = NULL;
    return list;
}

void insert_word(list_t *list, char *word) {
    node_t *node = (node_t *)calloc(1, sizeof(node_t));
    node->word = word;
    node->count = 1;
    if (list->head == NULL) {
        list->head = node;
        list->tail = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }
    list->tail->count = 1;
}

void print_list(list_t *list) {
    node_t *current = list->head;
    while (current != NULL) {
        printf("%s (%d)\n", current->word, current->count);
        current = current->next;
    }
}

void remove_word(list_t *list, char *word) {
    node_t *current = list->head;
    node_t *prev = NULL;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            current = list->head;
        } else {
            prev = current;
            current = current->next;
        }
    }
}