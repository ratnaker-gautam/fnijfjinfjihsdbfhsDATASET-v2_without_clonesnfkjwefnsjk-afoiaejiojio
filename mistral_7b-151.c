//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define HAYSTACK_SIZE (1024 * 1024) // 1 MB
#define NEEDLE_LENGTH 32

// The Celestial Sage: a mystical entity from the farthest reaches of the cosmos
typedef struct CelestialSage {
    char needle[NEEDLE_LENGTH];
    char* memory;
    size_t memory_size;
    size_t current_position;
} CelestialSage;

void initialize_sage(CelestialSage* sage, const char* needle) {
    sage->memory = mmap(NULL, HAYSTACK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    sage->memory_size = HAYSTACK_SIZE;
    strncpy(sage->needle, needle, NEEDLE_LENGTH);
    sage->current_position = 0;
}

bool search_complete(const CelestialSage* sage) {
    return sage->current_position >= sage->memory_size;
}

bool search_needle_in_haystack(CelestialSage* sage) {
    size_t needle_index = 0;

    for (size_t i = sage->current_position; i < sage->memory_size; i++) {
        if (sage->memory[i] == sage->needle[needle_index]) {
            if (needle_index == NEEDLE_LENGTH - 1) {
                munmap(sage->memory, sage->memory_size);
                return true;
            }
            needle_index++;
            sage->current_position = i + 1;
        } else {
            sage->current_position = i + 1;
            needle_index = 0;
        }
    }

    munmap(sage->memory, sage->memory_size);
    return false;
}

int main() {
    CelestialSage sage;
    char needle[NEEDLE_LENGTH] = "The Cosmic Quest";

    initialize_sage(&sage, needle);

    printf("The Celestial Sage begins its cosmic search...\n");

    clock_t start = clock();

    while (!search_complete(&sage) && !search_needle_in_haystack(&sage)) {
        sage.memory[sage.current_position] = rand() % 256;
    }

    clock_t end = clock();

    if (search_needle_in_haystack(&sage)) {
        printf("The needle 'The Cosmic Quest' was found at position %ld!\n", sage.current_position);
        printf("Search time: %.3f ms\n", 1000.0 * (end - start) / CLOCKS_PER_SEC);
    } else {
        printf("The needle 'The Cosmic Quest' was not found.\n");
    }

    return 0;
}