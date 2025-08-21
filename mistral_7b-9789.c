//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_DB_SIZE 100
#define MAX_REC_SIZE 30

typedef struct {
    char name[MAX_REC_SIZE];
    int neo_points;
    char chip_id[10];
} record_t;

typedef struct {
    record_t data[MAX_DB_SIZE];
    int size;
} db_t;

void init_db(db_t* db) {
    db->size = 0;
}

int add_record(db_t* db, char* name, int neo_points, char* chip_id) {
    if (db->size >= MAX_DB_SIZE) {
        printf("Error: Database is full!\n");
        return 0;
    }

    strcpy(db->data[db->size].name, name);
    db->data[db->size].neo_points = neo_points;
    strcpy(db->data[db->size].chip_id, chip_id);

    db->size++;
    return 1;
}

int delete_record(db_t* db, char* chip_id) {
    int i;

    for (i = 0; i < db->size; i++) {
        if (strcmp(db->data[i].chip_id, chip_id) == 0) {
            memmove(&db->data[i], &db->data[i + 1], sizeof(record_t) * (db->size - i - 1));
            db->size--;
            return 1;
        }
    }

    printf("Error: Record not found!\n");
    return 0;
}

void search_record(db_t* db, char* name) {
    int i;

    for (i = 0; i < db->size; i++) {
        if (strcmp(db->data[i].name, name) == 0) {
            printf("Name: %s, Neo Points: %d, Chip ID: %s\n", db->data[i].name, db->data[i].neo_points, db->data[i].chip_id);
            return;
        }
    }

    printf("Error: Record not found!\n");
}

int main() {
    db_t db;
    init_db(&db);

    add_record(&db, "Johnny Mnemonic", 200, "CHP-001");
    add_record(&db, "Neo", 500, "CHP-002");
    add_record(&db, "Morpheus", 700, "CHP-003");

    search_record(&db, "Neo");

    delete_record(&db, "CHP-002");

    return 0;
}