//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATABASE_SIZE 1000
#define MAX_KEY_SIZE 50
#define MAX_VALUE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} DatabaseEntry;

DatabaseEntry database[MAX_DATABASE_SIZE];
int numEntries = 0;

void createDatabase() {
    numEntries = 0;
}

void addEntry(char* key, char* value) {
    if (numEntries >= MAX_DATABASE_SIZE) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(database[numEntries].key, key);
    strcpy(database[numEntries].value, value);
    numEntries++;
}

void deleteEntry(char* key) {
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(database[i].key, key) == 0) {
            numEntries--;
            memmove(&database[i], &database[i+1], sizeof(DatabaseEntry)*(numEntries-i));
            break;
        }
    }
}

void searchEntry(char* key) {
    int i;
    for (i = 0; i < numEntries; i++) {
        if (strcmp(database[i].key, key) == 0) {
            printf("Key: %s\nValue: %s\n", database[i].key, database[i].value);
        }
    }
}

void printDatabase() {
    int i;
    for (i = 0; i < numEntries; i++) {
        printf("Key: %s\nValue: %s\n", database[i].key, database[i].value);
    }
}

int main() {
    createDatabase();
    addEntry("Name", "John");
    addEntry("Age", "25");
    addEntry("Gender", "Male");
    printDatabase();
    searchEntry("Name");
    deleteEntry("Age");
    printDatabase();
    return 0;
}