//Falcon-180B DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define SIZE 100

typedef struct {
    char name[50];
    int age;
    float height;
} Person;

void generateRandomPerson(Person* person) {
    char* firstNames[] = {"John", "Jane", "Alice", "Bob", "Charlie", "David", "Emily", "Frank", "Grace", "Harry"};
    char* lastNames[] = {"Doe", "Smith", "Johnson", "Williams", "Brown", "Garcia", "Miller", "Jones", "Lee", "Davis"};
    char* names[2];
    names[0] = firstNames[rand() % 10];
    names[1] = lastNames[rand() % 10];
    strcpy(person->name, names[0]);
    strcat(person->name, " ");
    strcat(person->name, names[1]);
    person->age = rand() % 100;
    person->height = rand() % 100 + 1;
}

void printPerson(Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Height: %.2f\n", person->height);
}

int main() {
    srand(time(NULL));
    Person people[SIZE];
    int count = 0;

    while (count < SIZE) {
        Person* person = &people[count];
        generateRandomPerson(person);
        count++;
    }

    int choice;
    while (1) {
        printf("\nEnter your choice:\n");
        printf("1. Print all people\n");
        printf("2. Print a random person\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            for (int i = 0; i < count; i++) {
                printPerson(&people[i]);
            }
            break;
        case 2:
            int randomIndex = rand() % count;
            printPerson(&people[randomIndex]);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}