//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[32];
    int age;
    char address[64];
    char phone[16];
} Person;

typedef struct {
    Person people[100];
    int count;
} Database;

Database db;

void addPerson(Person person) {
    if (db.count >= 100) {
        printf("Database is full!\n");
        return;
    }

    db.people[db.count++] = person;
}

void printPerson(Person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Address: %s\n", person.address);
    printf("Phone: %s\n", person.phone);
}

void printDatabase() {
    for (int i = 0; i < db.count; i++) {
        printPerson(db.people[i]);
    }
}

int main() {
    Person person1 = {"John Doe", 30, "123 Main Street", "555-1212"};
    Person person2 = {"Jane Doe", 25, "456 Elm Street", "555-1213"};

    addPerson(person1);
    addPerson(person2);

    printDatabase();

    return 0;
}