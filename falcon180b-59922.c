//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE 150
#define MAX_PERSON_COUNT 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} person;

person *database;
int person_count = 0;

void init_database() {
    database = (person *)malloc(MAX_PERSON_COUNT * sizeof(person));
    if (database == NULL) {
        printf("Error: Failed to allocate memory for database.\n");
        exit(1);
    }
    for (int i = 0; i < MAX_PERSON_COUNT; i++) {
        strcpy(database[i].name, "");
        database[i].age = 0;
    }
}

void add_person(char *name, int age) {
    if (person_count >= MAX_PERSON_COUNT) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(database[person_count].name, name);
    database[person_count].age = age;
    person_count++;
}

void search_person(char *name) {
    for (int i = 0; i < person_count; i++) {
        if (strcmp(name, database[i].name) == 0) {
            printf("Name: %s\nAge: %d\n", database[i].name, database[i].age);
            return;
        }
    }
    printf("Person not found.\n");
}

int main() {
    init_database();
    char name[MAX_NAME_LENGTH];
    int age;

    while (1) {
        printf("Enter name: ");
        scanf("%s", name);
        printf("Enter age: ");
        scanf("%d", &age);
        add_person(name, age);
    }

    return 0;
}