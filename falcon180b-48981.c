//Falcon-180B DATASET v1.0 Category: Error handling ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

typedef struct {
    int id;
    char name[100];
    int age;
} Person;

Person *create_person(int id, char *name, int age) {
    Person *person = malloc(sizeof(Person));
    if (person == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(1);
    }
    person->id = id;
    strncpy(person->name, name, 99);
    person->age = age;
    return person;
}

void delete_person(Person *person) {
    free(person);
}

Person *read_person(FILE *file) {
    Person *person = malloc(sizeof(Person));
    if (fscanf(file, "%d %s %d\n", &person->id, person->name, &person->age)!= 3) {
        fprintf(stderr, "Error: Invalid input format.\n");
        delete_person(person);
        return NULL;
    }
    return person;
}

bool write_person(FILE *file, Person *person) {
    return fprintf(file, "%d %s %d\n", person->id, person->name, person->age) == 13;
}

int main() {
    FILE *file = fopen("data.txt", "r+");
    if (file == NULL) {
        fprintf(stderr, "Error: File not found or could not be opened.\n");
        return 1;
    }

    Person *person = NULL;
    while ((person = read_person(file))!= NULL) {
        printf("ID: %d, Name: %s, Age: %d\n", person->id, person->name, person->age);
    }

    rewind(file);

    while (true) {
        char action[10];
        printf("Enter action (r/w/q): ");
        scanf("%s", action);
        if (strcmp(action, "r") == 0) {
            person = read_person(file);
            if (person == NULL) {
                fprintf(stderr, "Error: Invalid input format.\n");
            }
        } else if (strcmp(action, "w") == 0) {
            printf("Enter ID: ");
            scanf("%d", &person->id);
            printf("Enter name (max 99 characters): ");
            scanf("%99s", person->name);
            printf("Enter age: ");
            scanf("%d", &person->age);
            if (!write_person(file, person)) {
                fprintf(stderr, "Error: File write failed.\n");
            }
        } else if (strcmp(action, "q") == 0) {
            break;
        } else {
            fprintf(stderr, "Error: Invalid action.\n");
        }
    }

    fclose(file);
    return 0;
}