//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int age;
    float weight;
    float height;
} Person;

Person create_person() {
    Person person;
    strcpy(person.name, "");
    person.age = 0;
    person.weight = 0;
    person.height = 0;
    return person;
}

void set_name(Person* person, char* name) {
    strcpy(person->name, name);
}

void set_age(Person* person, int age) {
    person->age = age;
}

void set_weight(Person* person, float weight) {
    person->weight = weight;
}

void set_height(Person* person, float height) {
    person->height = height;
}

char* get_name(Person* person) {
    return person->name;
}

int get_age(Person* person) {
    return person->age;
}

float get_weight(Person* person) {
    return person->weight;
}

float get_height(Person* person) {
    return person->height;
}

float calculate_bmi(Person* person) {
    float bmi = (person->weight / (person->height * person->height)) * 703;
    return bmi;
}

void print_person(Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Weight: %f\n", person->weight);
    printf("Height: %f\n", person->height);
    printf("BMI: %f\n", calculate_bmi(person));
}

int main() {
    Person person = create_person();
    set_name(&person, "John");
    set_age(&person, 30);
    set_weight(&person, 80);
    set_height(&person, 1.8);

    print_person(&person);

    return 0;
}