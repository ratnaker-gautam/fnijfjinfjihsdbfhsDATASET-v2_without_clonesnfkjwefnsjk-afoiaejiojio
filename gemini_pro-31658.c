//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Database structure
typedef struct {
    int id;
    char *name;
    int age;
} Person;

// Database
Person database[100];
int databaseSize = 0;

// Insert a person into the database
void insertPerson(Person person) {
    database[databaseSize++] = person;
}

// Find a person in the database by ID
Person* findPersonById(int id) {
    for (int i = 0; i < databaseSize; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }
    return NULL;
}

// Print the database
void printDatabase() {
    for (int i = 0; i < databaseSize; i++) {
        printf("%d %s %d\n", database[i].id, database[i].name, database[i].age);
    }
}

// Main function
int main() {
    // Insert some people into the database
    insertPerson((Person) {1, "John", 20});
    insertPerson((Person) {2, "Jane", 25});
    insertPerson((Person) {3, "Bob", 30});

    // Print the database
    printDatabase();

    // Find a person in the database by ID
    Person* person = findPersonById(2);
    if (person != NULL) {
        printf("Found person: %d %s %d\n", person->id, person->name, person->age);
    } else {
        printf("Person not found\n");
    }

    return 0;
}