//LLAMA2-13B DATASET v1.0 Category: Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100
#define MAX_HEIGHT 2.0

// Structure to store information about a person
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    double height;
} person_t;

// Function to generate a random name for a person
void generate_name(person_t* person) {
    int i, j;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        person->name[i] = 'A' + (rand() % 26);
    }
}

// Function to calculate the age of a person based on their height
int calculate_age(double height) {
    int age;
    if (height < 1.5) {
        age = 0;
    } else if (height < 1.7) {
        age = 1;
    } else if (height < 1.9) {
        age = 2;
    } else {
        age = 3;
    }
    return age;
}

// Function to print information about a person
void print_person(person_t* person) {
    printf("Name: %s\nAge: %d\nHeight: %f\n", person->name, person->age, person->height);
}

int main() {
    person_t person;
    generate_name(&person);
    person.height = (double)rand() / RAND_MAX;
    person.age = calculate_age(person.height);
    print_person(&person);
    return 0;
}