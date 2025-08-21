//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    int age;
    float height;
} Person;

void printPerson(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Height: %.2f\n", person->height);
}

int main() {
    FILE *file;
    Person *persons = NULL;
    int numPersons = 0;
    int i = 0;

    file = fopen("people.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    persons = malloc(sizeof(Person));
    if (persons == NULL) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    while (fscanf(file, "%[^,],%d,%.2f\n", persons->name, &persons->age, &persons->height) != EOF) {
        numPersons++;

        if (numPersons > 1) {
            Person *newPersons = realloc(persons, (numPersons + 1) * sizeof(Person));
            if (newPersons == NULL) {
                perror("Error reallocating memory");
                free(persons);
                fclose(file);
                return 1;
            }
            persons = newPersons;
            memmove(&persons[numPersons - 1], persons, sizeof(Person));
            persons[numPersons - 1].name[0] = '\0';
        }
    }

    fclose(file);

    for (i = 0; i < numPersons; i++) {
        printPerson(&persons[i]);
    }

    for (i = 0; i < numPersons; i++) {
        free(&persons[i].name);
        free(&persons[i]);
    }

    free(persons);

    return 0;
}