//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 1000000
#define BLOCK_SIZE 64
#define PADDING 3

#pragma pack(push, 1)
typedef struct {
    int id;
    char name[32];
} Person;
#pragma pack(pop)

void init_memory(void *ptr, size_t size) {
    memset(ptr, 0x0, size);
}

void populate_people(Person *people, size_t num) {
    for (size_t i = 0; i < num; ++i) {
        people[i].id = i;
        sprintf(people[i].name, "Person %d", i);
    }
}

size_t align_up(size_t size, size_t alignment) {
    return ((size + alignment - 1) & ~(alignment - 1));
}

void benchmark(void) {
    clock_t start = clock();

    size_t total_size = N * sizeof(Person);
    size_t aligned_size = align_up(total_size, BLOCK_SIZE * sizeof(Person) + PADDING);

    Person *people = calloc(1, aligned_size);
    if (!people) {
        fprintf(stderr, "Failed to allocate memory\n");
        exit(EXIT_FAILURE);
    }

    init_memory(people, aligned_size);
    populate_people(people, N);

    // Perform some computation on the data, e.g., sorting or searching

    free(people);

    clock_t end = clock();
    double time_elapsed = (end - start) / (double) CLOCKS_PER_SEC;
    printf("Time elapsed: %.9f seconds\n", time_elapsed);
}

int main() {
    benchmark();
    return EXIT_SUCCESS;
}