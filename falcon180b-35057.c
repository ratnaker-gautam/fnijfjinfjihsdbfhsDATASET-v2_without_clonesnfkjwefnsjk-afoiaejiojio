//Falcon-180B DATASET v1.0 Category: Database querying ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE 150

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person data[MAX_AGE];
    int count;
} Database;

void init_database(Database* db) {
    db->count = 0;
    for (int i = 0; i < MAX_AGE; i++) {
        strcpy(db->data[i].name, "");
        db->data[i].age = 0;
    }
}

void add_person(Database* db, char* name, int age) {
    if (db->count >= MAX_AGE) {
        printf("Error: Database is full.\n");
        return;
    }

    strncpy(db->data[db->count].name, name, MAX_NAME_LENGTH);
    db->data[db->count].age = age;
    db->count++;
}

void print_database(Database* db) {
    printf("Name\tAge\n");
    for (int i = 0; i < db->count; i++) {
        printf("%s\t%d\n", db->data[i].name, db->data[i].age);
    }
}

void query_database(Database* db, char* query) {
    char name[MAX_NAME_LENGTH];
    int age;

    sscanf(query, "SELECT * FROM database WHERE name = '%s' AND age = %d;", name, &age);

    Person result;
    result.age = 0;
    strcpy(result.name, "");

    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->data[i].name, name) == 0 && db->data[i].age == age) {
            strcpy(result.name, db->data[i].name);
            result.age = db->data[i].age;
            break;
        }
    }

    if (result.age == 0) {
        printf("Error: No results found.\n");
    } else {
        printf("Name: %s\nAge: %d\n", result.name, result.age);
    }
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "John", 25);
    add_person(&db, "Jane", 30);

    print_database(&db);

    query_database(&db, "SELECT * FROM database WHERE name = 'John' AND age = 25;");

    return 0;
}