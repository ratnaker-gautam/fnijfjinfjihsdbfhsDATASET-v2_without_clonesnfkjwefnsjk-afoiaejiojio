//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LEN 50
#define MAX_LETTERS_IN_NAME 26

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
} Person;

void print_person(Person *person) {
    printf("%s is %d years old and %c gender.\n", person->name, person->age, person->gender);
}

void initialize_person(Person *person, const char *name, int age, char gender) {
    strcpy(person->name, name);
    person->age = age;
    person->gender = gender;
}

void find_person(Person persons[], const char *name_to_find, int *person_index) {
    for (int i = 0; i < 10; i++) {
        if (strcmp(persons[i].name, name_to_find) == 0) {
            *person_index = i;
            return;
        }
    }
    *person_index = -1;
}

int main() {
    Person capulets[10];
    Person montagues[10];

    int capulet_len = 0;
    int montague_len = 0;

    // Capulets
    initialize_person(&capulets[capulet_len], "Romeo", 16, 'M');
    capulet_len++;
    initialize_person(&capulets[capulet_len], "Juliet", 13, 'F');
    capulet_len++;

    // Montagues
    initialize_person(&montagues[montague_len], "Tybalt", 31, 'M');
    montague_len++;
    initialize_person(&montagues[montague_len], "Mercutio", 29, 'M');
    montague_len++;

    char name_to_find[MAX_NAME_LEN];
    int person_index;

    while (1) {
        printf("Enter name to find (empty input to quit): ");
        scanf("%s", name_to_find);
        if (strcmp(name_to_find, "") == 0) {
            break;
        }

        find_person(capulets, name_to_find, &person_index);
        if (person_index >= 0) {
            print_person(&capulets[person_index]);
            continue;
        }

        find_person(montagues, name_to_find, &person_index);
        if (person_index >= 0) {
            print_person(&montagues[person_index]);
            continue;
        }

        printf("%s not found.\n", name_to_find);
    }

    return 0;
}