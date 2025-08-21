//Falcon-180B DATASET v1.0 Category: Memory management ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // maximum size of the array

typedef struct {
    char *name;
    int age;
} Person;

int main() {
    Person *people = NULL;
    int size = 0;

    // allocate memory for the array
    people = (Person*) malloc(MAX_SIZE * sizeof(Person));
    if (people == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    // initialize the array
    for (int i = 0; i < MAX_SIZE; i++) {
        people[i].name = NULL;
        people[i].age = 0;
    }

    // read data from a file
    FILE *file = fopen("data.txt", "r");
    if (file == NULL) {
        printf("File not found\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *name = strtok(line, ",");
        int age = atoi(strtok(NULL, ","));

        // allocate memory for the name
        people[size].name = (char*) malloc((strlen(name) + 1) * sizeof(char));
        if (people[size].name == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }

        // copy the name
        strcpy(people[size].name, name);

        // set the age
        people[size].age = age;

        size++;
    }

    // close the file
    fclose(file);

    // print the data
    for (int i = 0; i < size; i++) {
        printf("Name: %s, Age: %d\n", people[i].name, people[i].age);
    }

    // free the memory
    for (int i = 0; i < size; i++) {
        free(people[i].name);
    }
    free(people);

    return 0;
}