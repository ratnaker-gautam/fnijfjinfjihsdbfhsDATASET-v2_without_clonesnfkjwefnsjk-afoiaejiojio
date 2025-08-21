//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    int age;
} Person;

int main(int argc, char *argv[]) {
    Person people[100]; // Assuming we have a maximum of 100 people in our database

    // Initialize the database with some sample data
    strcpy(people[0].name, "Alice");
    people[0].age = 25;
    strcpy(people[1].name, "Bob");
    people[1].age = 30;
    strcpy(people[2].name, "Charlie");
    people[2].age = 35;

    // Display the number of elements in the database
    printf("Number of elements in the database: %d\n", sizeof(people) / sizeof(Person));

    // Display the menu of possible queries
    printf("Menu:\n");
    printf("1. Find a person by name\n");
    printf("2. Find a person by age\n");
    printf("3. Find the oldest person in the database\n");
    printf("4. Exit\n");

    // Get user input
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Process user input
    switch (choice) {
        case 1:
            printf("Enter the name of the person you are looking for: ");
            scanf("%s", people[choice].name);
            printf("Person found!\n");
            break;

        case 2:
            printf("Enter the age you are looking for: ");
            scanf("%d", &people[choice].age);
            printf("Person found!\n");
            break;

        case 3:
            int oldest_age = people[choice].age;
            for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
                if (people[i].age > oldest_age) {
                    oldest_age = people[i].age;
                }
            }
            printf("The oldest person in the database is %s (age: %d)\n", people[choice].name, oldest_age);
            break;

        case 4:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice!\n");
    }

    // Free memory used by the database
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        free(people[i].name);
    }
    free(people);

    return 0;
}