//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define NUM_ITERATIONS 10000

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
} Person;

void print_person(Person p) {
    printf("Name: %s, Age: %d\n", p.name, p.age);
}

void generate_person_names(Person *persons, int num_persons) {
    for (int i = 0; i < num_persons; i++) {
        sprintf(persons[i].name, "Person %d", i + 1);
        persons[i].age = rand() % 100;
    }
}

int main(void) {
    srand(time(NULL));

    Person *persons = malloc(NUM_ITERATIONS * sizeof(Person));
    if (!persons) {
        fprintf(stderr, "Failed to allocate memory for persons.\n");
        return EXIT_FAILURE;
    }

    printf("=== Cheerful Benchmarking ===\n");
    printf("Generating %d persons' data...\n", NUM_ITERATIONS);

    generate_person_names(persons, NUM_ITERATIONS);

    clock_t start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        print_person(persons[i]);
    }
    clock_t end = clock();

    double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nElapsed time: %.6f seconds\n", elapsed_time);

    free(persons);
    return EXIT_SUCCESS;
}