//Falcon-180B DATASET v1.0 Category: Error handling ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    int age;
    char address[MAX_LEN];
} Person;

int main() {
    Person *people = NULL;
    int num_people = 0;
    char input_buffer[MAX_LEN];
    char *token;

    // Read in the number of people
    printf("Enter the number of people: ");
    if (fgets(input_buffer, MAX_LEN, stdin) == NULL) {
        printf("Error: Failed to read input.\n");
        exit(1);
    }
    num_people = atoi(input_buffer);

    // Allocate memory for the people
    people = malloc(num_people * sizeof(Person));
    if (people == NULL) {
        printf("Error: Failed to allocate memory.\n");
        exit(1);
    }

    // Read in the information for each person
    for (int i = 0; i < num_people; i++) {
        printf("Enter the name of person #%d: ", i+1);
        if (fgets(input_buffer, MAX_LEN, stdin) == NULL) {
            printf("Error: Failed to read input.\n");
            exit(1);
        }
        strcpy(people[i].name, input_buffer);

        printf("Enter the age of person #%d: ", i+1);
        if (fgets(input_buffer, MAX_LEN, stdin) == NULL) {
            printf("Error: Failed to read input.\n");
            exit(1);
        }
        people[i].age = atoi(input_buffer);

        printf("Enter the address of person #%d: ", i+1);
        if (fgets(input_buffer, MAX_LEN, stdin) == NULL) {
            printf("Error: Failed to read input.\n");
            exit(1);
        }
        strcpy(people[i].address, input_buffer);
    }

    // Print out the information for each person
    for (int i = 0; i < num_people; i++) {
        printf("Person #%d:\n", i+1);
        printf("Name: %s\n", people[i].name);
        printf("Age: %d\n", people[i].age);
        printf("Address: %s\n\n", people[i].address);
    }

    // Free the memory allocated for the people
    free(people);

    return 0;
}