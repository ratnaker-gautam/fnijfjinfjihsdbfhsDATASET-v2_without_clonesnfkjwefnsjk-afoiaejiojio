//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char *name;
    int age;
} Person;

void paranoid_search(Person *people, int num_people, char *name) {
    bool found = false;
    int i;

    for (i = 0; i < num_people; i++) {
        if (strcmp(people[i].name, name) == 0) {
            found = true;
            break;
        }
    }

    if (found) {
        printf("Found %s, age %d\n", people[i].name, people[i].age);
    } else {
        printf("Not found\n");
    }
}

int main() {
    Person people[10];
    int num_people = 0;

    people[num_people].name = "Alice";
    people[num_people].age = 25;
    num_people++;

    people[num_people].name = "Bob";
    people[num_people].age = 30;
    num_people++;

    people[num_people].name = "Charlie";
    people[num_people].age = 35;
    num_people++;

    paranoid_search(people, num_people, "Alice");
    paranoid_search(people, num_people, "Bob");
    paranoid_search(people, num_people, "Charlie");

    return 0;
}