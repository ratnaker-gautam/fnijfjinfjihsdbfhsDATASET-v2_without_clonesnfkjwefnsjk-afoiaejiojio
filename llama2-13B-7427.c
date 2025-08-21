//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 256
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LEN];
    int age;
};

int main() {
    struct person person;
    int choice;

    // Initialize person struct with default values
    strcpy(person.name, "Unknown");
    person.age = 0;

    do {
        printf("Welcome to the Person Information Manager!\n");

        // Get name and age from user
        printf("Enter your name: ");
        fgets(person.name, MAX_NAME_LEN, stdin);
        person.age = get_age();

        // Check for invalid input
        if (person.age < 0 || person.age > MAX_AGE) {
            printf("Invalid age entered. Please try again.\n");
            continue;
        }

        // Print person information
        printf("Your name is %s, and you are %d years old.\n", person.name, person.age);

        // Ask user for choice
        printf("Would you like to add more information or exit? (1/2)\n");
        scanf("%d", &choice);

        // Handle user choice
        switch (choice) {
            case 1:
                // Add more information
                printf("Enter your address: ");
                fgets(person.name, MAX_NAME_LEN, stdin);
                printf("Enter your phone number: ");
                scanf("%d", &person.age);
                break;
            case 2:
                // Exit program
                printf("Goodbye! Please come again.\n");
                break;
            default:
                printf("Invalid choice entered. Please try again.\n");
                continue;
        }
    } while (choice != 2);

    return 0;
}

// Get age from user
int get_age() {
    int age;
    char input[MAX_NAME_LEN];

    // Prompt user for age
    printf("Enter your age: ");

    // Read input from user
    fgets(input, MAX_NAME_LEN, stdin);

    // Convert string to integer
    age = atoi(input);

    // Check for invalid input
    if (age < 0 || age > MAX_AGE) {
        printf("Invalid age entered. Please try again.\n");
        return -1;
    }

    return age;
}