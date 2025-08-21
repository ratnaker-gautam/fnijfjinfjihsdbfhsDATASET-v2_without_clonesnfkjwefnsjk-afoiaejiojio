//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define INITIAL_CAPACITY 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person *people;
    size_t size;
    size_t capacity;
} PersonList;

void initPersonList(PersonList *list) {
    list->capacity = INITIAL_CAPACITY;
    list->size = 0;
    list->people = malloc(list->capacity * sizeof(Person));
    if (list->people == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
}

void addPerson(PersonList *list, const char *name, int age) {
    if (list->size >= list->capacity) {
        list->capacity *= 2; // Double the capacity
        list->people = realloc(list->people, list->capacity * sizeof(Person));
        if (list->people == NULL) {
            perror("Failed to reallocate memory");
            exit(EXIT_FAILURE);
        }
    }
    strncpy(list->people[list->size].name, name, MAX_NAME_LENGTH - 1);
    list->people[list->size].name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
    list->people[list->size].age = age;
    list->size++;
}

void printPeople(const PersonList *list) {
    printf("List of People:\n");
    for (size_t i = 0; i < list->size; i++) {
        printf("Name: %s, Age: %d\n", list->people[i].name, list->people[i].age);
    }
}

void freePersonList(PersonList *list) {
    free(list->people);
    list->people = NULL; // Avoid dangling pointer
    list->size = 0;
    list->capacity = 0;
}

int main() {
    PersonList myFriends;
    initPersonList(&myFriends);
    
    addPerson(&myFriends, "Alice", 30);
    addPerson(&myFriends, "Bob", 25);
    addPerson(&myFriends, "Charlie", 35);
    addPerson(&myFriends, "David", 28);
    addPerson(&myFriends, "Eve", 22);
    
    // Adding more people to test dynamic resizing
    addPerson(&myFriends, "Frank", 40);
    addPerson(&myFriends, "Grace", 29);
    
    printPeople(&myFriends);
    
    freePersonList(&myFriends);
    return 0;
}