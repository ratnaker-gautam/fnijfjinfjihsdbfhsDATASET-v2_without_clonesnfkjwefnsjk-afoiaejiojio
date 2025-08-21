//LLAMA2-13B DATASET v1.0 Category: Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_LENGTH 1024
#define MAX_NAME_LENGTH 64

struct person {
    char name[MAX_NAME_LENGTH];
    int age;
    char address[MAX_LENGTH];
};

void print_name(struct person *person) {
    printf("%s %d", person->name, person->age);
}

int main() {
    struct person person;
    char command[MAX_LENGTH];
    char name[MAX_NAME_LENGTH];

    // Initialize person struct with random values
    srand(time(NULL));
    person.age = rand() % 100 + 1;
    strcpy(person.name, "Random Name");
    strcpy(person.address, "Random Address");

    while (1) {
        // Print current person information
        print_name(&person);

        // Get input from user
        printf("Enter a command (e.g., 'age', 'name', 'address'): ");
        fgets(command, MAX_LENGTH, stdin);

        // Execute command
        if (strcmp(command, "age") == 0) {
            printf("Current age: %d\n", person.age);
        } else if (strcmp(command, "name") == 0) {
            printf("Current name: %s\n", person.name);
        } else if (strcmp(command, "address") == 0) {
            printf("Current address: %s\n", person.address);
        } else {
            printf("Invalid command. Try again.\n");
        }

        // Get new name for person
        printf("Enter a new name for the person (up to %d characters): ", MAX_NAME_LENGTH);
        fgets(name, MAX_NAME_LENGTH, stdin);
        strcpy(person.name, name);

        // Get new address for person
        printf("Enter a new address for the person (up to %d characters): ", MAX_LENGTH);
        fgets(person.address, MAX_LENGTH, stdin);

        // Check if user wants to quit
        printf("Do you want to quit (y/n)? ");
        char quit = getchar();
        if (quit == 'y' || quit == 'Y') {
            break;
        }
    }

    return 0;
}