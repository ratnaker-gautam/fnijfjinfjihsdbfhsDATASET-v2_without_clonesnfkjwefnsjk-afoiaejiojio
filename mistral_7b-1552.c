//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_SIZE 10000
#define NUM_ITERATIONS 100000

typedef struct {
    int id;
    char name[50];
} Person;

void generate_people(Person *people) {
    for (int i = 0; i < MAX_SIZE; i++) {
        sprintf(people[i].name, "Person %d", i + 1);
        people[i].id = i + 1;
    }
}

void print_people(Person *people) {
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("ID: %d, Name: %s\n", people[i].id, people[i].name);
    }
}

int main() {
    Person *people;
    clock_t start, end;

    people = (Person *) malloc(MAX_SIZE * sizeof(Person));

    if (!people) {
        perror("Memory allocation failed");
        return 1;
    }

    start = clock();

    generate_people(people);

    end = clock();

    printf("Time taken to generate %d people: %f seconds\n", MAX_SIZE,
           (float)(end - start) / CLOCKS_PER_SEC);

    start = clock();

    print_people(people);

    end = clock();

    printf("Time taken to print %d people: %f seconds\n", MAX_SIZE,
           (float)(end - start) / CLOCKS_PER_SEC);

    free(people);

    return 0;
}