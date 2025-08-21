//Falcon-180B DATASET v1.0 Category: Memory management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
} Person;

void *my_malloc(size_t size) {
    printf("Custom malloc called with size: %zu\n", size);
    return malloc(size);
}

void *my_realloc(void *ptr, size_t size) {
    printf("Custom realloc called with size: %zu and pointer: %p\n", size, ptr);
    return realloc(ptr, size);
}

void my_free(void *ptr) {
    printf("Custom free called with pointer: %p\n", ptr);
    free(ptr);
}

int main() {
    Person *person = (Person *) my_malloc(sizeof(Person));
    if (person == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    strcpy(person->name, "John Doe");
    person->id = 1;
    person->age = 30;

    printf("Name: %s\nID: %d\nAge: %d\n", person->name, person->id, person->age);

    void *new_ptr = my_realloc(person, sizeof(Person) * 2);
    if (new_ptr == NULL) {
        printf("Reallocation failed!\n");
        exit(1);
    }

    person = (Person *) new_ptr;

    strcpy(person[1].name, "Jane Doe");
    person[1].id = 2;
    person[1].age = 28;

    printf("Name: %s\nID: %d\nAge: %d\n", person[1].name, person[1].id, person[1].age);

    my_free(person);

    return 0;
}