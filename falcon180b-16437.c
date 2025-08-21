//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: real-life
#include <stdio.h>

// Define a struct to represent a person
struct person {
    char name[50];
    int age;
    char gender;
};

// Function to print a person's information
void print_person(struct person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Gender: %c\n", person.gender);
}

// Function to set a person's age
void set_age(struct person* person, int age) {
    person->age = age;
}

// Function to increment a person's age
void increment_age(struct person* person) {
    person->age++;
}

// Function to compare two people by age
int compare_age(const void* a, const void* b) {
    const struct person* person_a = (const struct person*)a;
    const struct person* person_b = (const struct person*)b;

    if (person_a->age > person_b->age) {
        return 1;
    } else if (person_a->age < person_b->age) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    // Create an array of people
    struct person people[] = {
        {"Alice", 25, 'F'},
        {"Bob", 30, 'M'},
        {"Charlie", 20, 'M'},
        {"David", 28, 'M'},
        {"Eve", 22, 'F'}
    };

    // Sort the array by age
    qsort(people, sizeof(people) / sizeof(people[0]), sizeof(struct person), compare_age);

    // Print the sorted array
    for (int i = 0; i < sizeof(people) / sizeof(people[0]); i++) {
        print_person(people[i]);
    }

    return 0;
}