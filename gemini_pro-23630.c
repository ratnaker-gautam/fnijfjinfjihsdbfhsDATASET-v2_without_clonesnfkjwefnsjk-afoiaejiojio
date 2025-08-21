//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PARANOID_LEVEL 10

typedef struct {
    char *ptr;
    size_t size;
    int count;
} paranoid_allocation;

paranoid_allocation *paranoid_allocations[PARANOID_LEVEL];
int paranoid_allocation_count = 0;

void paranoid_init() {
    for (int i = 0; i < PARANOID_LEVEL; i++) {
        paranoid_allocations[i] = NULL;
    }
}

void paranoid_cleanup() {
    for (int i = 0; i < paranoid_allocation_count; i++) {
        if (paranoid_allocations[i]->ptr != NULL) {
            free(paranoid_allocations[i]->ptr);
        }
        free(paranoid_allocations[i]);
    }
}

void *paranoid_malloc(size_t size) {
    if (paranoid_allocation_count >= PARANOID_LEVEL) {
        return NULL;
    }

    paranoid_allocation *allocation = malloc(sizeof(paranoid_allocation));
    if (allocation == NULL) {
        return NULL;
    }

    allocation->ptr = malloc(size);
    if (allocation->ptr == NULL) {
        free(allocation);
        return NULL;
    }

    allocation->size = size;
    allocation->count = 0;

    paranoid_allocations[paranoid_allocation_count] = allocation;
    paranoid_allocation_count++;

    return allocation->ptr;
}

void *paranoid_realloc(void *ptr, size_t size) {
    for (int i = 0; i < paranoid_allocation_count; i++) {
        if (paranoid_allocations[i]->ptr == ptr) {
            if (paranoid_allocations[i]->size >= size) {
                return ptr;
            }

            void *new_ptr = realloc(ptr, size);
            if (new_ptr == NULL) {
                return NULL;
            }

            paranoid_allocations[i]->ptr = new_ptr;
            paranoid_allocations[i]->size = size;
            return new_ptr;
        }
    }

    return NULL;
}

void paranoid_free(void *ptr) {
    for (int i = 0; i < paranoid_allocation_count; i++) {
        if (paranoid_allocations[i]->ptr == ptr) {
            free(paranoid_allocations[i]->ptr);
            free(paranoid_allocations[i]);

            for (int j = i; j < paranoid_allocation_count - 1; j++) {
                paranoid_allocations[j] = paranoid_allocations[j + 1];
            }

            paranoid_allocation_count--;
            return;
        }
    }
}

void paranoid_check() {
    for (int i = 0; i < paranoid_allocation_count; i++) {
        void *ptr = paranoid_allocations[i]->ptr;
        size_t size = paranoid_allocations[i]->size;
        int count = paranoid_allocations[i]->count;

        if (ptr == NULL) {
            printf("Error: Allocation %d has a NULL pointer.\n", i);
        } else if (size == 0) {
            printf("Error: Allocation %d has a size of 0.\n", i);
        } else if (count == 0) {
            printf("Error: Allocation %d has a count of 0.\n", i);
        } else if (ptr != realloc(ptr, size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != malloc(size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != calloc(size, 1)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != memcpy(ptr, ptr, size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != memset(ptr, 0, size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strcpy(ptr, ptr)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strcat(ptr, ptr)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strncpy(ptr, ptr, size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strncat(ptr, ptr, size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strchr(ptr, 0)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strrchr(ptr, 0)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strstr(ptr, ptr)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strstr(ptr, ptr)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strlen(ptr)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strcmp(ptr, ptr)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strncmp(ptr, ptr, size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        } else if (ptr != strncmp(ptr, ptr, size)) {
            printf("Error: Allocation %d has a pointer that cannot be reallocated.\n", i);
        }
    }
}

int main() {
    paranoid_init();

    void *ptr = paranoid_malloc(1024);
    if (ptr == NULL) {
        printf("Error: Could not allocate memory.\n");
        return 1;
    }

    paranoid_check();

    paranoid_free(ptr);

    paranoid_cleanup();

    return 0;
}