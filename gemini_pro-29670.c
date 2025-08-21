//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Define a custom data type for a person
typedef struct {
    char *name;
    int age;
    double height;
} Person;

// Define a comparison function for sorting people by age
int compare_people_by_age(const void *a, const void *b) {
    const Person *person_a = (const Person *)a;
    const Person *person_b = (const Person *)b;

    return person_a->age - person_b->age;
}

// Define a comparison function for sorting people by height
int compare_people_by_height(const void *a, const void *b) {
    const Person *person_a = (const Person *)a;
    const Person *person_b = (const Person *)b;

    return (int)(person_a->height - person_b->height);
}

// Define a comparison function for sorting people by name
int compare_people_by_name(const void *a, const void *b) {
    const Person *person_a = (const Person *)a;
    const Person *person_b = (const Person *)b;

    return strcmp(person_a->name, person_b->name);
}

// Define a function to print a person
void print_person(const Person *person) {
    printf("%s (%d years old, %.2f cm tall)\n", person->name, person->age, person->height);
}

int main() {
    // Create an array of people
    Person people[] = {
        {"Alice", 25, 170.0},
        {"Bob", 30, 180.0},
        {"Carol", 22, 165.0},
        {"Dave", 28, 175.0},
        {"Eve", 24, 172.0},
    };

    // Sort the people by age
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_people_by_age);

    // Print the sorted people
    printf("People sorted by age:\n");
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        print_person(&people[i]);
    }

    // Sort the people by height
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_people_by_height);

    // Print the sorted people
    printf("\nPeople sorted by height:\n");
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        print_person(&people[i]);
    }

    // Sort the people by name
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_people_by_name);

    // Print the sorted people
    printf("\nPeople sorted by name:\n");
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        print_person(&people[i]);
    }

    return 0;
}