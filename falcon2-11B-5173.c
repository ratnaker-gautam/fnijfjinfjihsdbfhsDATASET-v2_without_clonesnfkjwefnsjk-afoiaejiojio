//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a database entry
typedef struct {
    char name[50];
    int score;
} DatabaseEntry;

// Array to hold all database entries
DatabaseEntry entries[100];
int numEntries = 0;

// Function to add a new entry to the database
void addEntry(char* name, int score) {
    // Create a new entry
    DatabaseEntry newEntry = {name, score};
    
    // Check if the database is full
    if (numEntries == sizeof(entries) / sizeof(entries[0])) {
        printf("Database is full, cannot add new entry.\n");
        return;
    }
    
    // Add the new entry to the database
    strcpy(entries[numEntries].name, name);
    entries[numEntries].score = score;
    numEntries++;
}

// Function to retrieve all entries from the database
DatabaseEntry* getAllEntries() {
    // Return the entire database as an array
    return entries;
}

// Function to retrieve the entry with the highest score from the database
DatabaseEntry* getMaxEntry() {
    // Find the entry with the highest score
    int maxScore = 0;
    DatabaseEntry* maxEntry = NULL;
    for (int i = 0; i < numEntries; i++) {
        if (entries[i].score > maxScore) {
            maxScore = entries[i].score;
            maxEntry = &entries[i];
        }
    }
    
    return maxEntry;
}

// Function to update an existing entry in the database
void updateEntry(char* name, int score) {
    // Find the entry with the matching name
    DatabaseEntry* entry = NULL;
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            entry = &entries[i];
            break;
        }
    }
    
    // Update the entry's score
    if (entry!= NULL) {
        entry->score = score;
    }
}

int main() {
    // Example usage of the database functions
    addEntry("John", 80);
    addEntry("Jane", 90);
    addEntry("Bob", 70);
    
    printf("All entries:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("Name: %s, Score: %d\n", entries[i].name, entries[i].score);
    }
    
    printf("Entry with highest score:\n");
    printf("Name: %s, Score: %d\n", getMaxEntry()->name, getMaxEntry()->score);
    
    printf("Updating entry with name 'John' to score 85:\n");
    updateEntry("John", 85);
    
    printf("All entries after update:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("Name: %s, Score: %d\n", entries[i].name, entries[i].score);
    }
    
    return 0;
}