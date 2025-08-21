//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to allocate memory dynamically
void *my_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("😱 Oh no! I can't believe I ran out of memory! 😱\n");
        return NULL;
    }
    printf("🎉 Yay! I just allocated %zu bytes of memory! 🎉\n", size);
    return ptr;
}

// Function to free memory dynamically
void my_free(void *ptr) {
    if (ptr == NULL) {
        printf("😐 Whoa, I'm not sure what you're trying to free... 😐\n");
        return;
    }
    printf("🔥 Bye-bye, %p! 🔥\n", ptr);
    free(ptr);
}

int main() {
    // Allocate some memory
    void *ptr = my_malloc(100);
    if (ptr == NULL) {
        printf("😱 Oops, I ran out of memory! 😱\n");
        return 1;
    }

    // Use the allocated memory
    char *str = (char *)ptr;
    strcpy(str, "Hello, world!");

    // Free the memory
    my_free(ptr);

    // Allocate more memory
    ptr = my_malloc(200);
    if (ptr == NULL) {
        printf("😱 Uh-oh, I ran out of memory again! 😱\n");
        return 1;
    }

    // Use the allocated memory
    char *str2 = (char *)ptr;
    strcpy(str2, "Goodbye, world!");

    // Free the memory
    my_free(ptr);

    return 0;
}