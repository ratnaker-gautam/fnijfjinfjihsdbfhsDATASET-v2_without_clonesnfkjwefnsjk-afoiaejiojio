//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 10

// Structure to store a person's name and phone number
struct person {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Function to print a list of people in a medieval format
void print_list(struct person *people, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("In the land of %s, there lived a noble knight named %s\n", people[i].name, people[i].phone_number);
    }
}

// Function to add a person to the list
void add_person(struct person *people, char *name, char *phone_number) {
    int i;

    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        if (people[i].name == NULL) {
            break;
        }
    }

    if (i == MAX_NAME_LENGTH) {
        printf("The kingdom is full! Sorry, we cannot add any more knights.\n");
        return;
    }

    strcpy(people[i].name, name);
    strcpy(people[i].phone_number, phone_number);
}

int main() {
    struct person people[10];
    int count = 0;

    // Add some people to the list
    add_person(people, "Sir Lancelot", "0123456789");
    add_person(people, "Lady Guinevere", "9876543210");
    add_person(people, "Sir Gawain", "4567890123");

    // Print the list
    print_list(people, count);

    return 0;
}