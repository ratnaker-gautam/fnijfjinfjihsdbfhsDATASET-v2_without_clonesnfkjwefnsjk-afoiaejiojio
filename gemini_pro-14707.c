//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the database structure
typedef struct {
    int id;
    char *name;
    int age;
} person_t;

// Define the database
person_t database[] = {
    { 1, "John", 30 },
    { 2, "Jane", 25 },
    { 3, "Bob", 40 },
    { 4, "Alice", 35 },
    { 5, "Tom", 28 }
};

// Define the number of records in the database
#define NUM_RECORDS sizeof(database) / sizeof(database[0])

// Define the query function
person_t *query(int id) {
    for (int i = 0; i < NUM_RECORDS; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }
    return NULL;
}

// Define the main function
int main() {
    // Get the current time
    time_t now = time(NULL);
    
    // Set the seed for the random number generator
    srand(now);
    
    // Generate a random number between 1 and the number of records in the database
    int id = rand() % NUM_RECORDS + 1;
    
    // Query the database for the person with the given ID
    person_t *person = query(id);
    
    // If the person was found, print their information
    if (person) {
        printf("ID: %d\n", person->id);
        printf("Name: %s\n", person->name);
        printf("Age: %d\n", person->age);
    } else {
        printf("No person found with the given ID\n");
    }
    
    return 0;
}