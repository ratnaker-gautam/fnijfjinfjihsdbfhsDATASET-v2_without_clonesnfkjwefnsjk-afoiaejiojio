//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define database structure
typedef struct {
    char name[50];
    int age;
    char address[100];
} db_entry;

// Define database
db_entry database[10];

// Function to insert data into database
void insert_data(char *name, int age, char *address) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            database[i].age = age;
            strcpy(database[i].address, address);
            break;
        }
    }
    if (i == 10) {
        printf("Database is full, cannot insert more data\n");
    }
}

// Function to retrieve data from database
void retrieve_data(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Name: %s, Age: %d, Address: %s\n", database[i].name, database[i].age, database[i].address);
            break;
        }
    }
    if (i == 10) {
        printf("No data found\n");
    }
}

// Function to update data in database
void update_data(char *name, int age, char *address) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            database[i].age = age;
            strcpy(database[i].address, address);
            break;
        }
    }
    if (i == 10) {
        printf("No data found\n");
    }
}

// Function to delete data from database
void delete_data(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Remove the entry from the database
            for (int j = i; j < 9; j++) {
                database[j] = database[j + 1];
            }
            database[9].name[0] = '\0';
            break;
        }
    }
    if (i == 10) {
        printf("No data found\n");
    }
}

int main() {
    srand(time(0));

    // Insert data into database
    insert_data("John", 25, "New York");
    insert_data("Jane", 30, "California");
    insert_data("Bob", 40, "Texas");

    // Retrieve data from database
    retrieve_data("John");

    // Update data in database
    update_data("Jane", 35, "Florida");

    // Delete data from database
    delete_data("Bob");

    return 0;
}