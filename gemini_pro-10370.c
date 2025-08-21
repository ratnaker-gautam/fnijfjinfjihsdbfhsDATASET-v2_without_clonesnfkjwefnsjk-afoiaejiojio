//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Declare a custom data structure to hold our surprise
typedef struct {
    int *data;
    size_t size;
} Surprise;

// This function will create a Surprise struct and fill it with some unexpected data
Surprise *createSurprise(size_t size) {
    Surprise *surprise = malloc(sizeof(Surprise));
    if (!surprise) {
        return NULL;  // Gasp! We ran out of memory!
    }
    surprise->data = malloc(size * sizeof(int));
    if (!surprise->data) {
        free(surprise);  // Oh no, another memory shortage!
        return NULL;
    }
    for (size_t i = 0; i < size; i++) {
        surprise->data[i] = rand() % 100;  // Populate with random numbers, just for fun
    }
    surprise->size = size;
    return surprise;  // Ta-da! Our surprise is ready
}

// And now, for the grand reveal!
void openSurprise(Surprise *surprise) {
    if (surprise == NULL) {
        printf("Oops, looks like the surprise is missing! :(\n");
        return;
    }

    printf("Behold, your surprise:\n");
    for (size_t i = 0; i < surprise->size; i++) {
        printf("%d ", surprise->data[i]);
    }
    printf("\n");

    // Don't forget to clean up the memory afterwards
    free(surprise->data);
    free(surprise);
}

int main() {
    // Let's create a delightful surprise of size 10
    Surprise *surprise = createSurprise(10);

    // Show me what you got!
    openSurprise(surprise);

    // And now, the surprise is no more
    return 0;
}