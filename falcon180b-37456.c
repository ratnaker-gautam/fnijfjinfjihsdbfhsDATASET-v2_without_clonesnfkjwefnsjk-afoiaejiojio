//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_LENGTH 50

typedef struct {
    char name[MAX_LENGTH];
    int age;
} Person;

void create(Person* people) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        strcpy(people[i].name, "");
        people[i].age = 0;
    }
}

int search(Person* people, char* name) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (strcmp(people[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void print(Person* people, int index) {
    if (index == -1) {
        printf("Not found.\n");
        return;
    }
    printf("Name: %s\n", people[index].name);
    printf("Age: %d\n", people[index].age);
}

int main() {
    Person people[MAX_SIZE];
    int size = 0;
    char name[MAX_LENGTH];
    int age;
    int index;

    create(people);

    while (1) {
        printf("Enter a name (or type 'exit' to quit): ");
        scanf("%s", name);

        if (strcmp(name, "exit") == 0) {
            break;
        }

        printf("Enter age: ");
        scanf("%d", &age);

        index = search(people, name);

        if (index == -1) {
            printf("Name not found. Enter 'y' to add, 'n' to search again: ");
            char choice;
            scanf(" %c", &choice);

            if (choice == 'y' || choice == 'Y') {
                index = size;
                strcpy(people[index].name, name);
                people[index].age = age;
                size++;
            }
        } else {
            print(people, index);
        }
    }

    return 0;
}