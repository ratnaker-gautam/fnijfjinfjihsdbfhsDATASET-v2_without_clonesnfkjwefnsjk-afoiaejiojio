//LLAMA2-13B DATASET v1.0 Category: Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 256
#define MAX_AGE 100
#define MAX_HEIGHT 200

struct person {
    char name[MAX_NAME_LENGTH];
    int age;
    int height;
};

int main() {
    struct person person;
    char command[10];

    // Initialize person struct with random values
    srand(time(NULL));
    person.age = rand() % MAX_AGE + 1;
    person.height = rand() % MAX_HEIGHT + 1;
    strcpy(person.name, "Random Person");

    while (1) {
        // Display person information
        printf("Name: %s\nAge: %d\nHeight: %d\n", person.name, person.age, person.height);

        // Read command from user
        fgets(command, 10, stdin);

        // Check if user entered "quit"
        if (strcmp(command, "quit") == 0) {
            break;
        }

        // Update person information based on user input
        if (strcmp(command, "age") == 0) {
            person.age = rand() % MAX_AGE + 1;
        } else if (strcmp(command, "height") == 0) {
            person.height = rand() % MAX_HEIGHT + 1;
        } else {
            // Ignore invalid input
        }
    }

    return 0;
}