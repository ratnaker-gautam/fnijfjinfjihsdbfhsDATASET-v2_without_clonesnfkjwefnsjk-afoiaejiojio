//Falcon-180B DATASET v1.0 Category: Error handling ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_SIZE 50

typedef struct {
    char name[MAX_NAME_SIZE];
    int age;
} Person;

int main() {
    Person *people = NULL;
    int num_people = 0;

    // Allocate memory for the array of people
    people = (Person*) malloc(10 * sizeof(Person));
    if (people == NULL) {
        printf("Error: Could not allocate memory for people.\n");
        return 1;
    }

    // Initialize the array of people
    for (int i = 0; i < 10; i++) {
        strcpy(people[i].name, "Unknown");
        people[i].age = 0;
    }

    // Read in data from a file
    FILE *file = fopen("data.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open data file.\n");
        free(people);
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *name = strtok(line, ",");
        int age = atoi(strtok(NULL, ","));

        // Check if the array is full
        if (num_people == 10) {
            printf("Error: Array is full. Cannot add more people.\n");
            fclose(file);
            free(people);
            return 1;
        }

        // Add the person to the array
        strcpy(people[num_people].name, name);
        people[num_people].age = age;
        num_people++;
    }

    fclose(file);

    // Print out the array of people
    printf("Name\tAge\n");
    for (int i = 0; i < num_people; i++) {
        printf("%s\t%d\n", people[i].name, people[i].age);
    }

    // Free the memory allocated for the array of people
    free(people);

    return 0;
}