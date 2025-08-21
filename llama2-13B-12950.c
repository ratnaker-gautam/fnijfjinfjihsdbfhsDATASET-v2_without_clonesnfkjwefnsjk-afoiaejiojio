//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to allocate memory for a string
void* my_malloc(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        printf("Oh no! malloc failed! 😱\n");
        return NULL;
    }
    printf("Memory allocated at address %p\n", p);
    return p;
}

// Function to deallocate memory for a string
void my_free(void* p) {
    if (p == NULL) {
        printf("Whoops! Trying to free NULL pointer 😳\n");
        return;
    }
    printf("Memory deallocated at address %p\n", p);
    free(p);
}

int main() {
    // Allocate memory for a string
    char* str = my_malloc(10);
    if (str == NULL) {
        printf("Error allocating memory 😞\n");
        return 1;
    }

    // Print the allocated memory
    printf("Allocated string: %s\n", str);

    // Deallocate memory for the string
    my_free(str);

    // Allocate memory for another string
    char* str2 = my_malloc(20);
    if (str2 == NULL) {
        printf("Error allocating memory 😞\n");
        return 1;
    }

    // Print the allocated memory
    printf("Allocated string 2: %s\n", str2);

    // Deallocate memory for the second string
    my_free(str2);

    return 0;
}