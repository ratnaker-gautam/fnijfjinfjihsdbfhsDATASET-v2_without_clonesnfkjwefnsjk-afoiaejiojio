//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int age;
    float height;
    float weight;
} Person;

typedef struct {
    Person data[MAX_SIZE];
    int size;
} People;

void init(People* p) {
    p->size = 0;
}

void add(People* p, Person* person) {
    if (p->size >= MAX_SIZE) {
        printf("Error: Cannot add more people.\n");
        return;
    }
    strcpy(p->data[p->size].name, person->name);
    p->data[p->size].age = person->age;
    p->data[p->size].height = person->height;
    p->data[p->size].weight = person->weight;
    p->size++;
}

void display(People* p) {
    printf("Displaying people:\n");
    for (int i = 0; i < p->size; i++) {
        printf("Name: %s\nAge: %d\nHeight: %.2f\nWeight: %.2f\n\n", p->data[i].name, p->data[i].age, p->data[i].height, p->data[i].weight);
    }
}

int main() {
    People people;
    init(&people);

    Person person1 = {"John", 25, 1.80, 75.5};
    Person person2 = {"Jane", 30, 1.65, 60.0};
    Person person3 = {"Mike", 20, 1.90, 80.5};

    add(&people, &person1);
    add(&people, &person2);
    add(&people, &person3);

    display(&people);

    return 0;
}