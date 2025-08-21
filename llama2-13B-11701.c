//LLAMA2-13B DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAX_NAME_LENGTH 32

// Structure to store information about a person
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char address[MAX_LENGTH];
} person_t;

// Function to generate a random name
void generate_name(person_t *person) {
    int i, j;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        person->name[i] = 'a' + (rand() % 26);
    }
}

// Function to generate a random address
void generate_address(person_t *person) {
    int i, j;
    for (i = 0; i < MAX_LENGTH; i++) {
        person->address[i] = 'a' + (rand() % 26);
    }
}

// Function to print a person's information
void print_person(person_t *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Address: %s\n", person->address);
}

int main() {
    person_t person;

    // Generate a random name and address for the person
    generate_name(&person);
    generate_address(&person);

    // Print the person's information
    print_person(&person);

    return 0;
}