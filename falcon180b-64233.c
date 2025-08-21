//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

// Define the structure for a single database entry
typedef struct {
    char name[50];
    int age;
    float salary;
} entry_t;

entry_t database[MAX_ENTRIES];
int num_entries = 0;

// Function to add a new entry to the database
void add_entry(char* name, int age, float salary) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }

    strcpy(database[num_entries].name, name);
    database[num_entries].age = age;
    database[num_entries].salary = salary;

    num_entries++;
}

// Function to search for an entry in the database by name
int search_by_name(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to sort the database by age in ascending order
void sort_by_age() {
    int i, j;
    entry_t temp;

    for (i = 0; i < num_entries - 1; i++) {
        for (j = i + 1; j < num_entries; j++) {
            if (database[j].age < database[i].age) {
                temp = database[i];
                database[i] = database[j];
                database[j] = temp;
            }
        }
    }
}

// Function to print the entire database
void print_database() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s %d $%.2f\n", database[i].name, database[i].age, database[i].salary);
    }
}

int main() {
    // Add some entries to the database
    add_entry("John Doe", 25, 50000);
    add_entry("Jane Smith", 30, 60000);
    add_entry("Bob Johnson", 40, 70000);

    // Print the database
    printf("Database:\n");
    print_database();

    // Sort the database by age
    sort_by_age();

    // Print the sorted database
    printf("\nSorted by Age:\n");
    print_database();

    return 0;
}