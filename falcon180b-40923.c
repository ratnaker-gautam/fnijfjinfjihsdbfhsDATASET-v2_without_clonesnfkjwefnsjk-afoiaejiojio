//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char gender;
} Person;

typedef struct {
    Person data[100];
    int size;
} People;

void create(People* people) {
    people->size = 0;
}

void add(People* people, char* name, int age, char gender) {
    if (people->size == 100) {
        printf("Error: People array is full.\n");
        return;
    }
    strcpy(people->data[people->size].name, name);
    people->data[people->size].age = age;
    people->data[people->size].gender = gender;
    people->size++;
}

void print(People* people) {
    printf("Name\tAge\tGender\n");
    for (int i = 0; i < people->size; i++) {
        printf("%s\t%d\t%c\n", people->data[i].name, people->data[i].age, people->data[i].gender);
    }
}

void search(People* people, char* name) {
    for (int i = 0; i < people->size; i++) {
        if (strcmp(people->data[i].name, name) == 0) {
            printf("%s was found.\n", name);
            return;
        }
    }
    printf("%s was not found.\n", name);
}

int main() {
    People people;
    create(&people);
    add(&people, "John", 25, 'M');
    add(&people, "Jane", 30, 'F');
    add(&people, "Bob", 40, 'M');
    add(&people, "Alice", 35, 'F');
    print(&people);
    search(&people, "Jane");
    search(&people, "Charlie");
    return 0;
}