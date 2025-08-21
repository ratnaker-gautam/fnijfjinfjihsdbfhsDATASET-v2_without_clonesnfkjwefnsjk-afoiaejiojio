//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 1024
#define THRESHOLD 0.5

struct node {
    char *word;
    int frequency;
    struct node *next;
};

struct heap {
    struct node *nodes;
    int size;
};

void init_heap(struct heap *h) {
    h->nodes = NULL;
    h->size = 0;
}

void insert_node(struct heap *h, char *word, int frequency) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->word = word;
    new_node->frequency = frequency;
    new_node->next = NULL;

    if (h->size == 0) {
        h->nodes = new_node;
    } else {
        struct node *current = h->nodes;
        while (current->next != NULL) {
            if (frequency > current->next->frequency) {
                break;
            }
            current = current->next;
        }
        current->next = new_node;
    }

    h->size++;
}

void heap_sort(struct heap *h) {
    int i, j, min_index;
    char *min_word;

    // Build a max heap
    for (i = (h->size - 1) / 2; i >= 0; i--) {
        sink(h, i);
    }

    // Sort the heap
    for (i = h->size - 1; i > 0; i--) {
        min_index = 0;
        min_word = h->nodes->word;
        for (j = 1; j < i; j++) {
            if (h->nodes->next->frequency > h->nodes->next->next->frequency) {
                min_index = j;
                min_word = h->nodes->next->word;
            }
        }
        exchange(h, min_index, i);
    }

    // Print the sorted list
    for (i = 0; i < h->size; i++) {
        printf("%s %d\n", h->nodes->word, h->nodes->frequency);
        h->nodes = h->nodes->next;
    }
}

void exchange(struct heap *h, int i, int j) {
    struct node *temp = h->nodes->next->next;
    h->nodes->next->next = h->nodes->next;
    h->nodes->next = temp;
}

void sink(struct heap *h, int i) {
    int j;
    struct node *temp;

    // Find the largest child node
    for (j = 2 * i + 1; j < h->size; j++) {
        if (h->nodes->next->frequency < h->nodes->next->next->frequency) {
            break;
        }
        h->nodes = h->nodes->next;
    }

    // Exchange the node with its largest child
    temp = h->nodes->next;
    h->nodes->next = h->nodes->next->next;
    h->nodes->next->next = temp;
}

int main() {
    struct heap *h = (struct heap *)malloc(sizeof(struct heap));
    init_heap(h);

    char *words[] = {"the", "quick", "brown", "fox", "jumps", "over", "lazy", "dog"};
    int frequencies[] = {5, 3, 2, 7, 2, 1, 1, 1};
    int i;

    for (i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        insert_node(h, words[i], frequencies[i]);
    }

    heap_sort(h);

    return 0;
}