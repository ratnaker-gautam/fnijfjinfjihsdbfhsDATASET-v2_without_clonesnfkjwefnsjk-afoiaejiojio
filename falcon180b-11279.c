//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[MAX_SIZE];
} Person;

void create_person(Person* person, int id, char* name) {
    person->id = id;
    strcpy(person->name, name);
}

void print_person(Person person) {
    printf("ID: %d, Name: %s\n", person.id, person.name);
}

void sort_people(Person* people, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (people[i].id > people[j].id) {
                Person temp = people[i];
                people[i] = people[j];
                people[j] = temp;
            }
        }
    }
}

int main() {
    Person people[MAX_SIZE];
    int count = 0;

    create_person(&people[count++], 1, "John");
    create_person(&people[count++], 3, "Jane");
    create_person(&people[count++], 2, "Bob");

    printf("Before sorting:\n");
    for (int i = 0; i < count; i++) {
        print_person(people[i]);
    }

    sort_people(people, count);

    printf("After sorting:\n");
    for (int i = 0; i < count; i++) {
        print_person(people[i]);
    }

    return 0;
}