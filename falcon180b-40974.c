//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int age;
    float height;
    float weight;
    int bmi;
} Person;

void init_person(Person* person) {
    strcpy(person->name, "");
    person->age = 0;
    person->height = 0;
    person->weight = 0;
    person->bmi = 0;
}

void set_name(Person* person, char* name) {
    strcpy(person->name, name);
}

void set_age(Person* person, int age) {
    person->age = age;
}

void set_height(Person* person, float height) {
    person->height = height;
}

void set_weight(Person* person, float weight) {
    person->weight = weight;
}

float calculate_bmi(Person* person) {
    return (person->weight / (person->height * person->height));
}

void print_person(Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Height: %f\n", person->height);
    printf("Weight: %f\n", person->weight);
    printf("BMI: %f\n", calculate_bmi(person));
}

int main() {
    Person person;
    init_person(&person);

    set_name(&person, "John Doe");
    set_age(&person, 30);
    set_height(&person, 1.8);
    set_weight(&person, 80);

    print_person(&person);

    return 0;
}