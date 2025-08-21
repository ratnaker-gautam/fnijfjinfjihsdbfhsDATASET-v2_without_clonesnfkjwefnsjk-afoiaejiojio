//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 256
#define MAX_AGE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} person;

void init_person(person *p) {
    p->name[0] = '\0';
    p->age = 0;
}

void set_name(person *p, char *name) {
    strncpy(p->name, name, MAX_NAME_LENGTH);
}

void set_age(person *p, int age) {
    p->age = age;
}

int get_age(person *p) {
    return p->age;
}

void print_person(person *p) {
    printf("Name: %s, Age: %d\n", p->name, p->age);
}

int main() {
    person p;
    init_person(&p);

    set_name(&p, "Alice");
    set_age(&p, 25);

    print_person(&p);

    // Error handling starts here
    if (p.age > MAX_AGE) {
        printf("Error: Age must be less than or equal to %d\n", MAX_AGE);
        return 1;
    }

    if (strlen(p.name) > MAX_NAME_LENGTH) {
        printf("Error: Name must be less than or equal to %d characters long\n", MAX_NAME_LENGTH);
        return 2;
    }

    // Error handling ends here

    print_person(&p);

    return 0;
}