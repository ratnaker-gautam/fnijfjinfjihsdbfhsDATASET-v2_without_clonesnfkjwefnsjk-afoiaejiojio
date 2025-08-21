//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define INITIAL_SIZE 5
#define INCREMENT_SIZE 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person *people;
    int count;
    int capacity;
} PeopleList;

void init_people_list(PeopleList *list) {
    list->capacity = INITIAL_SIZE;
    list->count = 0;
    list->people = (Person *)malloc(sizeof(Person) * list->capacity);
    if (list->people == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
}

void free_people_list(PeopleList *list) {
    free(list->people);
    list->people = NULL;
    list->count = 0;
    list->capacity = 0;
}

void add_person(PeopleList *list, const char *name, int age) {
    if (list->count >= list->capacity) {
        list->capacity += INCREMENT_SIZE;
        list->people = (Person *)realloc(list->people, sizeof(Person) * list->capacity);
        if (list->people == NULL) {
            fprintf(stderr, "Memory reallocation failed\n");
            exit(EXIT_FAILURE);
        }
    }
    strcpy(list->people[list->count].name, name);
    list->people[list->count].age = age;
    list->count++;
}

void print_people(const PeopleList *list) {
    printf("List of People:\n");
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d\n", list->people[i].name, list->people[i].age);
    }
}

void remove_person(PeopleList *list, const char *name) {
    int removed = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->people[i].name, name) == 0) {
            removed = 1;
        }
        if (removed && i < list->count - 1) {
            list->people[i] = list->people[i + 1]; // Shift left
        }
    }
    if (removed) {
        list->count--;
        printf("Removed %s from the list.\n", name);
    } else {
        printf("Person with the name %s not found.\n", name);
    }
}

int main() {
    PeopleList myPeople;
    init_people_list(&myPeople);

    add_person(&myPeople, "Alice", 30);
    add_person(&myPeople, "Bob", 24);
    add_person(&myPeople, "Charlie", 29);
    add_person(&myPeople, "David", 35);
    add_person(&myPeople, "Eve", 27);
    
    print_people(&myPeople);

    // Trying to add another person to trigger resizing
    add_person(&myPeople, "Frank", 22);

    print_people(&myPeople);

    remove_person(&myPeople, "Charlie");
    print_people(&myPeople);

    remove_person(&myPeople, "Not Found");
    
    // Free the allocated memory before exit
    free_people_list(&myPeople);
    
    return 0;
}