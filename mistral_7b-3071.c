//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A whimsical muse of memory management, personified as "Memsy"
typedef struct Memsy {
    size_t capacity;
    size_t size;
    void *memory;
} Memsy;

// A joyful dance of memory allocation and deallocation
Memsy *Memsy_new(size_t size) {
    Memsy *memsy = (Memsy *) malloc(sizeof(Memsy));
    if (memsy == NULL) {
        fprintf(stderr, "Oops! Memsy couldn't create a new memory box!\n");
        return NULL;
    }

    memsy->capacity = size;
    memsy->size = 0;
    memsy->memory = malloc(size);

    if (memsy->memory == NULL) {
        fprintf(stderr, "Memsy failed to fill the memory box with joyful memories!\n");
        free(memsy);
        return NULL;
    }

    return memsy;
}

// Memsy lovingly embraces new memories, expanding if necessary
void Memsy_push(Memsy *memsy, void *memory) {
    if (memsy->size >= memsy->capacity) {
        memsy->capacity *= 2;
        memsy->memory = realloc(memsy->memory, memsy->capacity * sizeof(void *));

        if (memsy->memory == NULL) {
            fprintf(stderr, "Memsy, with a sigh, could not expand her memory box!\n");
            Memsy_delete(memsy);
            return;
        }
    }

    memset((char *) memsy->memory + memsy->size * sizeof(void *), 0, sizeof(void *));
    memsy->size++;
    *(void **) ((char *) memsy->memory + memsy->size * sizeof(void *)) = memory;
}

// Memsy bids farewell to memories, freeing them from her box
void Memsy_delete(Memsy *memsy) {
    size_t i;

    for (i = 0; i < memsy->size; i++) {
        free(*(void **) ((char *) memsy->memory + i * sizeof(void *)));
    }

    free(memsy->memory);
    free(memsy);
}

// A delightful main function, where Memsy comes to play
int main() {
    Memsy *memsy = Memsy_new(10);

    if (memsy == NULL) {
        return 1;
    }

    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    int *d = malloc(sizeof(int));

    if (a == NULL || b == NULL || c == NULL || d == NULL) {
        Memsy_delete(memsy);
        return 1;
    }

    Memsy_push(memsy, a);
    Memsy_push(memsy, b);
    Memsy_push(memsy, c);
    Memsy_push(memsy, d);

    *a = 42;
    *b = 21;
    *c = 13;
    *d = 69;

    printf("Memsy's wonderful box contains:\n");
    for (size_t i = 0; i < memsy->size; i++) {
        void *memory = *(void **) ((char *) memsy->memory + i * sizeof(void *));
        int *number = (int *) memory;
        printf("Index %ld: %d\n", i, *number);
    }

    Memsy_delete(memsy);

    return 0;
}