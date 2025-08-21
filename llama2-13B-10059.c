//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Structure to hold the list of words
typedef struct {
    char *word;
    struct list_item *next;
} list_item_t;

// Structure to hold the list of words
typedef struct {
    list_item_t *head;
    list_item_t *tail;
} list_t;

// Function to sort the list of words
void sort_list(list_t *list) {
    // Step 1: Check if the list is empty
    if (list->head == NULL) {
        return;
    }

    // Step 2: Find the middle element of the list
    list_item_t *middle = list->head;
    list_item_t *second_half = NULL;
    list_item_t *first_half = NULL;

    // Step 3: Split the list into two halves
    if (list->head->next != NULL) {
        second_half = list->head->next;
        first_half = list->head;
    } else {
        second_half = list->head;
        first_half = NULL;
    }

    // Step 4: Recursively sort the two halves
    sort_list(list->head);
    sort_list(second_half);

    // Step 5: Combine the two sorted halves
    list->head = first_half;
    list->tail = second_half;
}

// Function to insert a word into the list
void insert_word(list_t *list, char *word) {
    list_item_t *new_item = malloc(sizeof(list_item_t));
    new_item->word = word;
    new_item->next = NULL;

    if (list->head == NULL) {
        list->head = new_item;
        list->tail = new_item;
    } else {
        list->tail->next = new_item;
        list->tail = new_item;
    }

    list->tail->next = NULL;
}

int main() {
    list_t *list = malloc(sizeof(list_t));

    // Insert some words into the list
    insert_word(list, "apple");
    insert_word(list, "banana");
    insert_word(list, "cherry");
    insert_word(list, "durian");
    insert_word(list, "elephant");

    // Sort the list
    sort_list(list);

    // Print the sorted list
    list_item_t *current = list->head;
    while (current != NULL) {
        printf("%s ", current->word);
        current = current->next;
    }

    return 0;
}