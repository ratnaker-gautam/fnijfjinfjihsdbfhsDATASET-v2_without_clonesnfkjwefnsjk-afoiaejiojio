//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Custom memory manager that tracks allocations and prints gratitude.
void *gratitude_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr) {
        printf("Thank you for choosing our memory manager! Here's your allocation at %p.\n", ptr);
    } else {
        printf("Oh no, we couldn't allocate memory. Please try again later. :(\n");
    }
    return ptr;
}

void gratitude_free(void *ptr) {
    if (ptr) {
        printf("Thank you for returning your memory to us! We'll take good care of it.\n");
        free(ptr);
    } else {
        printf("Oops, you tried to free a null pointer. That's not very grateful!\n");
    }
}

int main() {
    // Humbly request some memory.
    void *ptr1 = gratitude_malloc(512);
    if (!ptr1) {
        return 1; // Sadness!
    }

    // Use the memory gratefully.
    printf("Oh, how wonderful! We have memory to use!\n");

    // Express our gratitude for the memory.
    gratitude_free(ptr1);

    // Never take memory for granted!
    void *ptr2 = gratitude_malloc(1024);
    if (!ptr2) {
        return 1; // More sadness!
    }

    // Use the memory wisely and respectfully.
    printf("Thank you again for the opportunity to manage your memory!\n");

    // Finish by giving back the memory with a heart full of gratitude.
    gratitude_free(ptr2);

    // Let's end with a grateful note.
    printf("Thank you for using our memory manager! We appreciate your gratitude.\n");
    return 0; // Joy!
}