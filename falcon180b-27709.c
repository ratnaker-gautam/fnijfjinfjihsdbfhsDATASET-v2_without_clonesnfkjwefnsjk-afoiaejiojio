//Falcon-180B DATASET v1.0 Category: Memory management ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *name;
    int age;
} Person;

void init_person(Person *p) {
    p->name = NULL;
    p->age = 0;
}

void set_name(Person *p, char *name) {
    if (p->name!= NULL) {
        free(p->name);
    }
    p->name = strdup(name);
}

void set_age(Person *p, int age) {
    p->age = age;
}

int get_age(Person *p) {
    return p->age;
}

char *get_name(Person *p) {
    return p->name;
}

void delete_person(Person *p) {
    if (p->name!= NULL) {
        free(p->name);
    }
    free(p);
}

int main() {
    Person *person = malloc(sizeof(Person));
    if (person == NULL) {
        printf("Error: Out of memory\n");
        return 1;
    }

    init_person(person);

    set_name(person, "John");
    set_age(person, 30);

    printf("Name: %s\nAge: %d\n", get_name(person), get_age(person));

    delete_person(person);
    return 0;
}