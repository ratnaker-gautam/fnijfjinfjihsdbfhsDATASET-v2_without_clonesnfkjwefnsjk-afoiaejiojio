//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a shape-shifting creature
typedef struct {
    char name[50];
    char description[100];
    int age;
} Creature;

// Structure to represent a database record
typedef struct {
    char name[50];
    char description[100];
    int age;
} Record;

// Function to read a record from the database
void read_record(FILE *file, Record *record) {
    fscanf(file, "%s %s %d\n", record->name, record->description, &record->age);
}

// Function to write a record to the database
void write_record(FILE *file, Record *record) {
    fprintf(file, "%s %s %d\n", record->name, record->description, record->age);
}

// Function to search for a creature in the database
int search_creature(FILE *file, Creature *creature) {
    int found = 0;
    Record record;
    while (fscanf(file, "%s %s %d\n", record.name, record.description, &record.age) == 3) {
        if (strcmp(record.name, creature->name) == 0 && strcmp(record.description, creature->description) == 0) {
            found = 1;
            break;
        }
    }
    return found;
}

// Function to create a new creature in the database
void create_creature(FILE *file, Creature *creature) {
    Record record;
    strcpy(record.name, creature->name);
    strcpy(record.description, creature->description);
    record.age = creature->age;
    write_record(file, &record);
}

// Function to update a creature's age in the database
void update_age(FILE *file, Creature *creature) {
    Record record;
    strcpy(record.name, creature->name);
    strcpy(record.description, creature->description);
    record.age = creature->age;
    write_record(file, &record);
}

// Function to destroy a creature in the database
void destroy_creature(FILE *file, Creature *creature) {
    Record record;
    strcpy(record.name, creature->name);
    strcpy(record.description, creature->description);
    record.age = creature->age;
    write_record(file, &record);
}

// Function to print a creature's information
void print_creature(FILE *file, Creature *creature) {
    Record record;
    strcpy(record.name, creature->name);
    strcpy(record.description, creature->description);
    record.age = creature->age;
    fprintf(file, "%s %s %d\n", record.name, record.description, record.age);
}

int main() {
    // Open the database file
    FILE *file = fopen("database.txt", "w");
    if (file == NULL) {
        printf("Error opening the database file.\n");
        return 1;
    }

    // Create a new creature
    Creature creature;
    strcpy(creature.name, "Dragon");
    strcpy(creature.description, "A fearsome creature with scales and wings.");
    creature.age = 1000;

    // Write the creature to the database
    write_record(file, &creature);

    // Read the creature from the database
    read_record(file, &creature);

    // Print the creature's information
    print_creature(file, &creature);

    // Update the creature's age
    creature.age = 2000;
    update_age(file, &creature);

    // Print the updated creature's information
    print_creature(file, &creature);

    // Search for a creature in the database
    if (search_creature(file, &creature) == 1) {
        printf("Found the creature!\n");
    } else {
        printf("Creature not found.\n");
    }

    // Destroy the creature in the database
    destroy_creature(file, &creature);

    // Close the database file
    fclose(file);

    return 0;
}