//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_STRING_LENGTH 1000

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
    float salary;
} Person;

typedef struct {
    int num_people;
    Person people[MAX_STRING_LENGTH];
} Group;

void generate_random_person(Person* person) {
    strcpy(person->name, "John Doe");
    person->age = rand() % 100;
    person->salary = 1000000.0;
}

void generate_random_group(Group* group) {
    group->num_people = rand() % 10 + 1;
    for (int i = 0; i < group->num_people; i++) {
        generate_random_person(&group->people[i]);
    }
}

int main() {
    srand(time(NULL));

    Group group;
    generate_random_group(&group);

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the name of the person you want to calculate the mortgage for: ");
    char name[MAX_STRING_LENGTH];
    scanf("%s", name);

    Person* person = NULL;
    for (int i = 0; i < group.num_people; i++) {
        if (strcmp(group.people[i].name, name) == 0) {
            person = &group.people[i];
            break;
        }
    }

    if (person == NULL) {
        printf("Sorry, %s is not a member of the group.\n", name);
        return 1;
    }

    printf("Hello, %s! We're here to help you calculate your mortgage.\n", person->name);
    printf("Your age: %d\n", person->age);
    printf("Your salary: $%.2f\n", person->salary);

    return 0;
}