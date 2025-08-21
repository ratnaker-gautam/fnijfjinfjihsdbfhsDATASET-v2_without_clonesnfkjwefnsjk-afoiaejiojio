//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 256
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LENGTH];
    int age;
};

int main() {
    struct person person;
    int status;

    // Example 1: Missing required field
    person.age = 25;
    status = validate_person(person);
    if (status == -1) {
        printf("Error: Missing required field 'name'\n");
        return 1;
    }

    // Example 2: Invalid field value
    person.name[0] = 'x';
    status = validate_person(person);
    if (status == -2) {
        printf("Error: Invalid field value 'x' in 'name'\n");
        return 1;
    }

    // Example 3: Out-of-range field value
    person.age = 150;
    status = validate_person(person);
    if (status == -3) {
        printf("Error: Out-of-range field value '150' in 'age'\n");
        return 1;
    }

    // Example 4: Successful validation
    person.name[0] = 'A';
    person.age = 25;
    status = validate_person(person);
    if (status == 0) {
        printf("Valid person: %s, %d\n", person.name, person.age);
        return 0;
    }

    return 1;
}

int validate_person(struct person person) {
    int status = 0;

    if (strlen(person.name) == 0) {
        status = -1;
    } else if (person.age < 0 || person.age > MAX_AGE) {
        status = -2;
    }

    return status;
}