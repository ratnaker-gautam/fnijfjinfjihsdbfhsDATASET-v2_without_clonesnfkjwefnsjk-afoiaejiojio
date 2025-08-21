//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} person_t;

void init_person(person_t* p) {
    strcpy(p->name, "Uninitialized");
    p->age = 0;
}

void set_name(person_t* p, char* new_name) {
    strcpy(p->name, new_name);
}

void set_age(person_t* p, int new_age) {
    p->age = new_age;
}

void print_person(person_t* p) {
    printf("Name: %s, Age: %d\n", p->name, p->age);
}

int main() {
    person_t person = {0};

    // Initialize person with default values
    init_person(&person);

    // Set name and age
    set_name(&person, "Alice");
    set_age(&person, 25);

    // Print person information
    print_person(&person);

    // Change name and age
    set_name(&person, "Bob");
    set_age(&person, 30);

    // Print person information again
    print_person(&person);

    return 0;
}