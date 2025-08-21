//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: satisfied
// C Database Querying Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store information about a person
struct person {
    char name[50];
    int age;
    char gender[10];
};

// Function to print a person's information
void print_person(struct person p) {
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Gender: %s\n", p.gender);
}

int main() {
    // Array to store all the people
    struct person people[100];

    // Initialize the array
    for (int i = 0; i < 100; i++) {
        people[i].name[0] = '\0';
        people[i].age = 0;
        people[i].gender[0] = '\0';
    }

    // Prompt the user to enter a query
    char query[50];
    printf("Enter a query: ");
    scanf("%s", query);

    // Check if the query is valid
    if (strcmp(query, "print") == 0) {
        // Print all the people
        for (int i = 0; i < 100; i++) {
            print_person(people[i]);
        }
    } else if (strcmp(query, "add") == 0) {
        // Add a new person
        struct person new_person;
        printf("Enter name: ");
        scanf("%s", new_person.name);
        printf("Enter age: ");
        scanf("%d", &new_person.age);
        printf("Enter gender: ");
        scanf("%s", new_person.gender);
        people[0] = new_person;
    } else if (strcmp(query, "find") == 0) {
        // Find a person by name
        char name[50];
        printf("Enter name: ");
        scanf("%s", name);
        for (int i = 0; i < 100; i++) {
            if (strcmp(people[i].name, name) == 0) {
                print_person(people[i]);
                break;
            }
        }
    } else {
        // Invalid query
        printf("Invalid query.\n");
    }

    return 0;
}