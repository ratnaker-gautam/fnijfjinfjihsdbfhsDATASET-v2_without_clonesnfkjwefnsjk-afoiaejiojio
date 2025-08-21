//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[32];
    int age;
    char address[64];
} Person;

typedef struct {
    int id;
    char name[32];
    int num_people;
    Person people[10];
} Family;

typedef struct {
    int id;
    char name[32];
    int num_families;
    Family families[10];
} Town;

int main() {
    // Create a town
    Town town;
    strcpy(town.name, "My Town");
    town.id = 1;
    town.num_families = 2;

    // Create two families
    Family family1;
    strcpy(family1.name, "Family 1");
    family1.id = 1;
    family1.num_people = 3;

    Family family2;
    strcpy(family2.name, "Family 2");
    family2.id = 2;
    family2.num_people = 4;

    // Add the families to the town
    town.families[0] = family1;
    town.families[1] = family2;

    // Create some people
    Person person1;
    strcpy(person1.name, "John");
    person1.age = 30;
    strcpy(person1.address, "123 Main Street");

    Person person2;
    strcpy(person2.name, "Jane");
    person2.age = 25;
    strcpy(person2.address, "456 Elm Street");

    Person person3;
    strcpy(person3.name, "Bob");
    person3.age = 40;
    strcpy(person3.address, "789 Oak Street");

    Person person4;
    strcpy(person4.name, "Alice");
    person4.age = 35;
    strcpy(person4.address, "1011 Pine Street");

    // Add the people to the families
    family1.people[0] = person1;
    family1.people[1] = person2;
    family1.people[2] = person3;

    family2.people[0] = person4;

    // Print the town information
    printf("Town: %s\n", town.name);
    printf("ID: %d\n", town.id);
    printf("Number of families: %d\n", town.num_families);

    // Print the family information
    for (int i = 0; i < town.num_families; i++) {
        Family family = town.families[i];
        printf("Family: %s\n", family.name);
        printf("ID: %d\n", family.id);
        printf("Number of people: %d\n", family.num_people);

        // Print the person information
        for (int j = 0; j < family.num_people; j++) {
            Person person = family.people[j];
            printf("Person: %s\n", person.name);
            printf("Age: %d\n", person.age);
            printf("Address: %s\n", person.address);
        }
    }

    return 0;
}