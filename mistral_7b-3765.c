//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Magical memory allocator, inspired by the ancient wise turtle, Torto
typedef struct MemCell {
    size_t size;
    void* data;
    struct MemCell* next;
} MemCell;

MemCell* heapStart = NULL;
MemCell* heapEnd = NULL;

void* Torto_Malloc(size_t size) {
    MemCell* newCell = (MemCell*) malloc(sizeof(MemCell) + size);

    if (newCell == NULL) {
        // Torto sighs, "I am out of space in my magical shell, come back later."
        return NULL;
    }

    newCell->size = size;
    newCell->data = (void*) ((char*) newCell + sizeof(MemCell));
    newCell->next = NULL;

    if (heapEnd == NULL) {
        // First allocation, initialize heapStart and heapEnd
        heapStart = newCell;
        heapEnd = newCell;
    } else {
        heapEnd->next = newCell;
        heapEnd = newCell;
    }

    // Torto chuckles, "Your request was granted, mortal."
    return newCell->data;
}

void Torto_Free(void* ptr) {
    MemCell* current = heapStart;

    if (current == NULL) {
        // Torto scoffs, "You are trying to free unallocated memory, I see through your tricks."
        return;
    }

    while (current != NULL) {
        MemCell* next = current->next;

        if (ptr >= current->data && ptr < (current->data + current->size)) {
            // Torto nods, "I remember this allocation. You may take your leave."
            free(current);
            current = next;
        } else {
            current = next;
        }
    }
}

int main() {
    char* story = Torto_Malloc(100);

    if (story == NULL) {
        // Torto mutters, "You ask too much of my magical powers."
        return 1;
    }

    strcpy(story, "Once upon a time, in a far-off land, there was a wise and powerful turtle named Torto.");
    printf("%s\n", story);

    int numberOfWords = 10;
    int wordLength = 5;

    for (int i = 0; i < numberOfWords; ++i) {
        char* word = (char*) Torto_Malloc(wordLength + 1);

        if (word == NULL) {
            // Torto grumbles, "I cannot create every word at once, give me a moment to breathe."
            break;
        }

        printf("Enter word %d: ", i + 1);
        scanf("%s", word);

        strcat(story, word);
        strcat(story, " ");

        Torto_Free(word);
    }

    printf("\nYour unique story is:\n%s\n", story);

    Torto_Free(story);

    return 0;
}