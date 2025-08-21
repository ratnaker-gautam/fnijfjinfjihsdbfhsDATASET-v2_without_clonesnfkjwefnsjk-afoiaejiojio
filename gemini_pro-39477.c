//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
    char *name;
    char *value;
} database_entry;

// Define the database
database_entry database[] = {
    { "name", "John Doe" },
    { "age", "30" },
    { "city", "New York" }
};

// Define the number of entries in the database
#define NUM_ENTRIES (sizeof(database) / sizeof(database_entry))

// Print the database
void print_database(void) {
    for (int i = 0; i < NUM_ENTRIES; i++) {
        printf("%s: %s\n", database[i].name, database[i].value);
    }
}

// Query the database
char *query_database(char *name) {
    for (int i = 0; i < NUM_ENTRIES; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return database[i].value;
        }
    }

    return NULL;
}

// Main function
int main(void) {
    // Print the database
    print_database();

    // Query the database
    char *value = query_database("age");

    if (value != NULL) {
        printf("The age is: %s\n", value);
    } else {
        printf("The name was not found in the database.\n");
    }

    return 0;
}