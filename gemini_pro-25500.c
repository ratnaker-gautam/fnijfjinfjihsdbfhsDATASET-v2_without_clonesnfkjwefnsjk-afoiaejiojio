//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    int age;
    char address[50];
} person_t;

typedef struct {
    int id;
    char name[50];
    int num_people;
    person_t *people;
} department_t;

typedef struct {
    int id;
    char name[50];
    int num_departments;
    department_t *departments;
} company_t;

int main() {
    company_t company;
    department_t department;
    person_t person;

    strcpy(company.name, "Acme Corporation");
    company.id = 1;
    company.num_departments = 2;

    company.departments = malloc(sizeof(department_t) * company.num_departments);

    strcpy(department.name, "Sales");
    department.id = 1;
    department.num_people = 3;

    department.people = malloc(sizeof(person_t) * department.num_people);

    strcpy(person.name, "John Doe");
    person.age = 30;
    strcpy(person.address, "123 Main Street");

    department.people[0] = person;

    strcpy(person.name, "Jane Doe");
    person.age = 25;
    strcpy(person.address, "456 Elm Street");

    department.people[1] = person;

    strcpy(person.name, "Bill Smith");
    person.age = 40;
    strcpy(person.address, "789 Oak Street");

    department.people[2] = person;

    company.departments[0] = department;

    strcpy(department.name, "Marketing");
    department.id = 2;
    department.num_people = 2;

    department.people = malloc(sizeof(person_t) * department.num_people);

    strcpy(person.name, "Mary Johnson");
    person.age = 35;
    strcpy(person.address, "1011 Pine Street");

    department.people[0] = person;

    strcpy(person.name, "Bob Jones");
    person.age = 45;
    strcpy(person.address, "1213 Maple Street");

    department.people[1] = person;

    company.departments[1] = department;

    printf("Company: %s\n", company.name);
    printf("Departments:\n");
    for (int i = 0; i < company.num_departments; i++) {
        printf("  %s\n", company.departments[i].name);
        printf("    People:\n");
        for (int j = 0; j < company.departments[i].num_people; j++) {
            printf("      %s\n", company.departments[i].people[j].name);
        }
    }

    return 0;
}