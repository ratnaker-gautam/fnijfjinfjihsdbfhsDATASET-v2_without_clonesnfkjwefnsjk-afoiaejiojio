//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the data structure for a person
typedef struct person {
    char name[50];
    int age;
    int health;
    int strength;
    int agility;
} Person;

// Define the data structure for a location
typedef struct location {
    char name[50];
    int danger;
    int supplies;
} Location;

// Define the data structure for a day
typedef struct day {
    Person person;
    Location location;
    int event;
} Day;

// Function to initialize a person
void init_person(Person* person) {
    strcpy(person->name, "Unknown");
    person->age = 25;
    person->health = 100;
    person->strength = 50;
    person->agility = 50;
}

// Function to initialize a location
void init_location(Location* location) {
    strcpy(location->name, "Unknown");
    location->danger = 0;
    location->supplies = 0;
}

// Function to initialize a day
void init_day(Day* day) {
    init_person(&day->person);
    init_location(&day->location);
    day->event = 0;
}

// Function to print a person
void print_person(Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Health: %d\n", person->health);
    printf("Strength: %d\n", person->strength);
    printf("Agility: %d\n", person->agility);
}

// Function to print a location
void print_location(Location* location) {
    printf("Name: %s\n", location->name);
    printf("Danger: %d\n", location->danger);
    printf("Supplies: %d\n", location->supplies);
}

// Function to print a day
void print_day(Day* day) {
    printf("Day %d:\n", day->event);
    printf("Person:\n");
    print_person(&day->person);
    printf("Location:\n");
    print_location(&day->location);
}

// Function to simulate a day
void simulate_day(Day* day) {
    int random_event = rand() % 3;

    switch(random_event) {
        case 0: // Nothing happens
            day->event = 1;
            break;
        case 1: // Encounter a survivor
            printf("You encounter a survivor.\n");
            break;
        case 2: // Find supplies
            day->location.supplies += rand() % 6;
            printf("You find %d supplies.\n", day->location.supplies);
            break;
    }
}

// Main function
int main() {
    srand(time(NULL));

    Day day;
    init_day(&day);

    for(int i = 1; i <= 7; i++) {
        simulate_day(&day);
        print_day(&day);
    }

    return 0;
}