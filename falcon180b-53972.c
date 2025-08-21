//Falcon-180B DATASET v1.0 Category: Memory management ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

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

void print_person(Person *p) {
    printf("Name: %s\nAge: %d\n", p->name, p->age);
}

void free_person(Person *p) {
    if (p->name!= NULL) {
        free(p->name);
    }
}

int main() {
    Person p1, p2;

    init_person(&p1);
    init_person(&p2);

    set_name(&p1, "John");
    set_age(&p1, 25);

    set_name(&p2, "Jane");
    set_age(&p2, 30);

    print_person(&p1);
    print_person(&p2);

    free_person(&p1);
    free_person(&p2);

    return 0;
}