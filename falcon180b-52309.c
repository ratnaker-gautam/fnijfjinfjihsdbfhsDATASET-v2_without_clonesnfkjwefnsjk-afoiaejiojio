//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

// Define the structure for each entry in the database
typedef struct {
    char name[50];
    int age;
    char city[50];
} Entry;

// Define the database
Entry database[MAX_ENTRIES];
int num_entries = 0;

// Function to add an entry to the database
void add_entry(char* name, int age, char* city) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(database[num_entries].name, name);
    database[num_entries].age = age;
    strcpy(database[num_entries].city, city);
    num_entries++;
}

// Function to search the database for a specific entry
int search_entry(char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display all entries in the database
void display_all_entries() {
    printf("Name\tAge\tCity\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\t%s\n", database[i].name, database[i].age, database[i].city);
    }
}

// Function to delete an entry from the database
void delete_entry(int index) {
    if (index >= num_entries || index < 0) {
        printf("Error: Entry not found.\n");
        return;
    }
    num_entries--;
    for (int i = index; i < num_entries; i++) {
        strcpy(database[i].name, database[i+1].name);
        database[i].age = database[i+1].age;
        strcpy(database[i].city, database[i+1].city);
    }
}

int main() {
    add_entry("John Doe", 25, "New York");
    add_entry("Jane Smith", 30, "Los Angeles");
    add_entry("Bob Johnson", 35, "Chicago");
    display_all_entries();
    delete_entry(1);
    display_all_entries();
    return 0;
}