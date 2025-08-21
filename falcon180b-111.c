//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEXES 10

typedef struct {
    char field[100];
    int value;
    int index;
} Index;

typedef struct {
    char filename[100];
    FILE *fp;
    int num_records;
    Index indexes[MAX_INDEXES];
} Database;

void load_database(Database *db) {
    char line[1000];
    char *token;
    int i = 0;
    while (fgets(line, sizeof(line), db->fp)!= NULL) {
        db->num_records++;
        token = strtok(line, ",");
        strcpy(db->indexes[i].field, token);
        db->indexes[i].value = atoi(token);
        db->indexes[i].index = i;
        i++;
        if (i >= MAX_INDEXES) break;
    }
}

void create_index(Database *db, char *field, int value) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (db->indexes[i].field[0] == '\0') {
            strcpy(db->indexes[i].field, field);
            db->indexes[i].value = value;
            db->indexes[i].index = i;
            break;
        }
    }
}

void search_index(Database *db, char *field, int value) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (db->indexes[i].field[0]!= '\0' &&
            strcmp(db->indexes[i].field, field) == 0 &&
            db->indexes[i].value == value) {
            printf("Record found at index %d\n", db->indexes[i].index);
        }
    }
}

int main() {
    Database db;
    strcpy(db.filename, "data.csv");
    db.fp = fopen(db.filename, "r");
    if (db.fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    load_database(&db);
    create_index(&db, "name", 123);
    search_index(&db, "name", 123);
    fclose(db.fp);
    return 0;
}