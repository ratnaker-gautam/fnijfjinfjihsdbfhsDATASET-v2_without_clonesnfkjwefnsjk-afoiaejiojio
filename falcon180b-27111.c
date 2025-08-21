//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_VALUES 1000
#define MAX_NAME 50

typedef struct {
    char name[MAX_NAME];
    int value;
} Person;

Person people[MAX_SIZE];
int num_people = 0;

void add_person(char* name, int value) {
    if (num_people == MAX_SIZE) {
        printf("Error: Too many people!\n");
        return;
    }
    strcpy(people[num_people].name, name);
    people[num_people].value = value;
    num_people++;
}

void search_people(char* name) {
    int i;
    for (i = 0; i < num_people; i++) {
        if (strcmp(people[i].name, name) == 0) {
            printf("Found person: %s (%d)\n", people[i].name, people[i].value);
        }
    }
    if (i == num_people) {
        printf("Person not found.\n");
    }
}

int main() {
    add_person("Alice", 25);
    add_person("Bob", 30);
    add_person("Charlie", 35);
    add_person("David", 40);
    add_person("Eve", 45);

    search_people("Charlie");
    search_people("Dave");

    return 0;
}