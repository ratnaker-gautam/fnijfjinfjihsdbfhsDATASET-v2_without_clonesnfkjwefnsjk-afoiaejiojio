//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person data[100];
    int count;
} Database;

void initDatabase(Database* db) {
    db->count = 0;
}

int addPerson(Database* db, char* name, int age) {
    if (db->count >= 100) {
        return -1;
    }

    strcpy(db->data[db->count].name, name);
    db->data[db->count].age = age;
    db->count++;

    return 0;
}

int searchDatabase(Database* db, char* name) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->data[i].name, name) == 0) {
            printf("Found person: %s, age: %d\n", db->data[i].name, db->data[i].age);
            return 0;
        }
    }

    printf("Person not found.\n");
    return -1;
}

void printDatabase(Database* db) {
    for (int i = 0; i < db->count; i++) {
        printf("Name: %s, Age: %d\n", db->data[i].name, db->data[i].age);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    addPerson(&db, "John", 30);
    addPerson(&db, "Jane", 25);
    addPerson(&db, "Bob", 40);

    printDatabase(&db);

    char searchName[MAX_NAME_LENGTH];
    printf("Enter name to search: ");
    scanf("%s", searchName);

    searchDatabase(&db, searchName);

    return 0;
}