//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *name;
    int age;
} Person;

Person people[MAX_SIZE];
int num_people = 0;

void add_person(char *name, int age) {
    if (num_people >= MAX_SIZE) {
        printf("Error: Maximum number of people reached.\n");
        return;
    }

    Person p = {name, age};
    people[num_people++] = p;
}

int search_people(char *name) {
    for (int i = 0; i < num_people; i++) {
        if (strcmp(people[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void print_person(int index) {
    if (index < 0 || index >= num_people) {
        printf("Error: Invalid index.\n");
        return;
    }

    printf("Name: %s\n", people[index].name);
    printf("Age: %d\n", people[index].age);
}

int main() {
    add_person("Alice", 25);
    add_person("Bob", 30);
    add_person("Charlie", 20);

    int index = search_people("Bob");
    if (index >= 0) {
        print_person(index);
    }

    return 0;
}