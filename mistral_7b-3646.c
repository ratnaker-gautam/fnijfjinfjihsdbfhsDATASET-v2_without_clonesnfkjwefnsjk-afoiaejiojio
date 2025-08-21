//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000
#define MIN_NUM 0
#define MAX_NUM 100

typedef struct {
    int id;
    char name[50];
    float height;
    float weight;
} Person;

Person createPerson(int id, const char *name, float height, float weight) {
    Person newPerson = {id, name, height, weight};
    return newPerson;
}

bool isValidName(const char *name) {
    int len = strlen(name);
    if (len < 1 || len > 50)
        return false;
    for (int i = 0; name[i] != '\0'; ++i) {
        if (!isalnum(name[i]))
            return false;
    }
    return true;
}

void printPerson(const Person *person) {
    printf("ID: %d\n", person->id);
    printf("Name: %s\n", person->name);
    printf("Height: %.2f\n", person->height);
    printf("Weight: %.2f\n", person->weight);
}

void generateRandomPerson(Person *person) {
    person->id = rand() % (MAX_NUM + 1) + MIN_NUM;
    person->height = (float) rand() / RAND_MAX * 2 + 0.5;
    person->weight = (float) rand() / RAND_MAX * 50 + 50;
    if (!isValidName("TestName")) {
        do {
            strcpy(person->name, "Name");
            person->name[strlen("Name")] = rand() % 26 + 'A';
            person->name[strlen("Name") + 1] = rand() % 26 + 'A';
        } while (!isValidName(person->name));
    } else {
        strcpy(person->name, "TestName");
    }
}

void printArrayOfPeople(const Person people[], int size) {
    for (int i = 0; i < size; ++i) {
        printPerson(&people[i]);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Person array[MAX_SIZE];

    int size = 0;
    while (size < 5) {
        generateRandomPerson(&array[size]);
        size++;
    }

    printArrayOfPeople(array, size);

    return EXIT_SUCCESS;
}