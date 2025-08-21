//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_INDEXES 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int index;
} Index;

typedef struct {
    int num_indexes;
    Index indexes[MAX_INDEXES];
} Database;

void init_database(Database* db) {
    db->num_indexes = 0;
}

int add_index(Database* db, char* name) {
    if (db->num_indexes >= MAX_INDEXES) {
        return -1;
    }

    Index index;
    strncpy(index.name, name, MAX_NAME_LENGTH);
    index.name[MAX_NAME_LENGTH - 1] = '\0';
    index.index = db->num_indexes;

    db->indexes[db->num_indexes++] = index;
    return 0;
}

int search_index(Database* db, char* name) {
    for (int i = 0; i < db->num_indexes; i++) {
        if (strcmp(db->indexes[i].name, name) == 0) {
            return db->indexes[i].index;
        }
    }

    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_index(&db, "Name");
    add_index(&db, "Age");
    add_index(&db, "Email");

    int name_index = search_index(&db, "Name");
    int age_index = search_index(&db, "Age");
    int email_index = search_index(&db, "Email");

    printf("Name index: %d\n", name_index);
    printf("Age index: %d\n", age_index);
    printf("Email index: %d\n", email_index);

    return 0;
}