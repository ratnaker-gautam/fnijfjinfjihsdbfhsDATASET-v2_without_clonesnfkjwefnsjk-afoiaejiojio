//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
    char *name;
    char *email;
    int age;
} Person;

// Define the database
Person database[] = {
    {"John Doe", "john.doe@example.com", 30},
    {"Jane Doe", "jane.doe@example.com", 25},
    {"Peter Parker", "peter.parker@example.com", 20},
    {"Mary Jane Watson", "mary.jane.watson@example.com", 19},
};

// Define the number of records in the database
const int NUM_RECORDS = sizeof(database) / sizeof(database[0]);

// Define the query function
int query(char *name) {
    // Iterate over the database
    for (int i = 0; i < NUM_RECORDS; i++) {
        // If the name matches, return the index
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }

    // If the name is not found, return -1
    return -1;
}

// Define the main function
int main() {
    // Get the name to query
    char *name = "Peter Parker";

    // Query the database
    int index = query(name);

    // If the name was found, print the record
    if (index != -1) {
        printf("Name: %s\n", database[index].name);
        printf("Email: %s\n", database[index].email);
        printf("Age: %d\n", database[index].age);
    } else {
        printf("Name not found.\n");
    }

    return 0;
}