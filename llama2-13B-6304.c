//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 50

// Structure to hold a person's name and message
typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} person;

// Array to store the list of people
person people[10];

// Function to greet people and print their messages
void greet_and_print(person *people, int num_people) {
    int i;
    for (i = 0; i < num_people; i++) {
        printf("Hello, %s! %s\n", people[i].name, people[i].message);
    }
}

// Function to add a person to the list
void add_person(person *people, char *name, char *message) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strlen(people[i].name) == 0) {
            strcpy(people[i].name, name);
            strcpy(people[i].message, message);
            break;
        }
    }
}

int main() {
    int num_people = 0;

    // Add some people to the list
    add_person(people, "Alice", "Hello, world!");
    add_person(people, "Bob", "How are you?");
    add_person(people, "Charlie", "I'm doing well, thanks.");

    // Greet and print the messages of all the people
    greet_and_print(people, num_people);

    return 0;
}