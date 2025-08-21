//Falcon-180B DATASET v1.0 Category: Memory management ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[20];
    int age;
} Person;

void create_person(Person **person) {
    *person = (Person *) malloc(sizeof(Person));
    if (*person == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    memset(*person, 0, sizeof(Person));
}

void set_person_id(Person *person, int id) {
    person->id = id;
}

void set_person_name(Person *person, char *name) {
    strcpy(person->name, name);
}

void set_person_age(Person *person, int age) {
    person->age = age;
}

void print_person(Person *person) {
    printf("ID: %d\nName: %s\nAge: %d\n", person->id, person->name, person->age);
}

void delete_person(Person **person) {
    free(*person);
    *person = NULL;
}

int main() {
    Person *person = NULL;

    create_person(&person);

    set_person_id(person, 1);
    set_person_name(person, "John Doe");
    set_person_age(person, 30);

    print_person(person);

    delete_person(&person);

    return 0;
}