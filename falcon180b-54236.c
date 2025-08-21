//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float height;
    float weight;
    float bmi;
} person;

void create_person(person *p) {
    printf("Enter name: ");
    scanf("%s", p->name);

    printf("Enter age: ");
    scanf("%d", &p->age);

    printf("Enter height (in cm): ");
    scanf("%f", &p->height);

    printf("Enter weight (in kg): ");
    scanf("%f", &p->weight);

    p->bmi = p->weight / (p->height * p->height);
}

void display_person(person p) {
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Height (in cm): %0.2f\n", p.height);
    printf("Weight (in kg): %0.2f\n", p.weight);
    printf("BMI: %0.2f\n", p.bmi);
}

void sort_people(person *people, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (people[j].bmi > people[j + 1].bmi) {
                person temp = people[j];
                people[j] = people[j + 1];
                people[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n;
    printf("Enter number of people: ");
    scanf("%d", &n);

    person people[n];

    for (int i = 0; i < n; i++) {
        create_person(&people[i]);
    }

    sort_people(people, n);

    printf("Sorted by BMI:\n");
    for (int i = 0; i < n; i++) {
        display_person(people[i]);
    }

    return 0;
}