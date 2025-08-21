//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct Person {
    char name[MAX_NAME_LENGTH];
    int age;
    struct Person *next;
} Person;

Person *create_person(const char *name, int age) {
    Person *new_person = (Person *) malloc(sizeof(Person));
    if (!new_person) {
        fprintf(stderr, "Out of memory!\n");
        return NULL;
    }

    strcpy(new_person->name, name);
    new_person->age = age;
    new_person->next = NULL;

    return new_person;
}

void free_person(Person *person) {
    free(person);
}

void print_persons(Person *persons) {
    Person *current = persons;

    while (current != NULL) {
        printf("Name: %s, Age: %d\n", current->name, current->age);
        current = current->next;
    }
}

int main() {
    Person *capulets = NULL;
    Person *montagues = NULL;

    capulets = create_person("Giovanni Capulet", 45);
    montagues = create_person("Lord Montague", 50);

    Romeo_s_love(capulets, montagues);

    print_persons(capulets);
    print_persons(montagues);

    Juliet_lives_on(capulets, montagues);

    free_person(capulets);
    free_person(montagues);

    return 0;
}

void Romeo_s_love(Person *capulets, Person *montagues) {
    Person *romio = create_person("Romeo Montague", 16);
    Person *juliet = create_person("Juliet Capulet", 13);

    romio->next = capulets;
    capulets->next = romio;

    juliet->next = montagues;
    montagues->next = juliet;
}

void Juliet_lives_on(Person *capulets, Person *montagues) {
    Person *tybalt = create_person("Tybalt Capulet", 30);
    Person *mercutio = create_person("Mercutio Montague", 25);

    tybalt->next = capulets;
    capulets->next = tybalt;

    mercutio->next = montagues;
    montagues->next = mercutio;
}