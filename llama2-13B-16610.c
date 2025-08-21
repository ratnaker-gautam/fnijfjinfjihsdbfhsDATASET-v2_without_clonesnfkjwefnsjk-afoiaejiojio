//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definition of a person struct
typedef struct {
    char *name;
    char *email;
    int age;
} person;

// Function to print a person's details
void print_person(person p) {
    printf("Name: %s\n", p.name);
    printf("Email: %s\n", p.email);
    printf("Age: %d\n", p.age);
}

int main() {
    // Create a person struct
    person p = {
        .name = "Alice",
        .email = "alice@example.com",
        .age = 25
    };

    // Print the person's details
    print_person(p);

    // Modify the person's details
    p.name = "Bob";
    p.email = "bob@example.com";
    p.age = 30;

    // Print the modified person's details
    print_person(p);

    // Create a second person struct
    person q = {
        .name = "Charlie",
        .email = "charlie@example.com",
        .age = 35
    };

    // Print the second person's details
    print_person(q);

    // Combine the two person structs into a single struct
    person r = {
        .name = p.name,
        .email = p.email,
        .age = p.age + q.age
    };

    // Print the combined person's details
    print_person(r);

    return 0;
}