//Falcon-180B DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    char name[20];
} Person;

void swap(Person* a, Person* b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

int compareByName(const void* a, const void* b) {
    return strcmp(((Person*)a)->name, ((Person*)b)->name);
}

int compareByAge(const void* a, const void* b) {
    return ((Person*)a)->data - ((Person*)b)->data;
}

int main() {
    srand(time(NULL));

    Person people[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; ++i) {
        people[i].data = rand() % 100;
        sprintf(people[i].name, "Person %d", i + 1);
    }

    puts("Unsorted list:");
    for (int i = 0; i < MAX_SIZE; ++i) {
        printf("%s (%d years old)\n", people[i].name, people[i].data);
    }

    qsort(people, MAX_SIZE, sizeof(Person), compareByName);
    puts("\nSorted by name:");
    for (int i = 0; i < MAX_SIZE; ++i) {
        printf("%s (%d years old)\n", people[i].name, people[i].data);
    }

    qsort(people, MAX_SIZE, sizeof(Person), compareByAge);
    puts("\nSorted by age:");
    for (int i = 0; i < MAX_SIZE; ++i) {
        printf("%s (%d years old)\n", people[i].name, people[i].data);
    }

    return 0;
}