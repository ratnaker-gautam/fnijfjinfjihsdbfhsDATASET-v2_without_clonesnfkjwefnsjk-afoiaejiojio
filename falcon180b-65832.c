//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX 1000
#define MAX_KEY_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    int value;
} Record;

typedef struct {
    Record records[MAX_INDEX];
    int num_records;
} Database;

void create_database(Database *db) {
    db->num_records = 0;
}

int compare_keys(const void *a, const void *b) {
    Record *rec1 = (Record *)a;
    Record *rec2 = (Record *)b;

    return strcmp(rec1->key, rec2->key);
}

void insert_record(Database *db, char *key, int value) {
    Record new_rec;

    strncpy(new_rec.key, key, MAX_KEY_LENGTH);
    new_rec.value = value;

    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            db->records[i].value = value;
            return;
        }
    }

    qsort(db->records, db->num_records, sizeof(Record), compare_keys);

    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].key, key)!= 0) {
            strncpy(db->records[db->num_records].key, key, MAX_KEY_LENGTH);
            db->records[db->num_records].value = value;
            db->num_records++;
            return;
        }
    }
}

int search_record(Database *db, char *key) {
    int i;

    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            return db->records[i].value;
        }
    }

    return -1;
}

int main() {
    Database db;
    create_database(&db);

    insert_record(&db, "John", 25);
    insert_record(&db, "Jane", 30);
    insert_record(&db, "Doe", 35);

    int value1 = search_record(&db, "John");
    int value2 = search_record(&db, "Jane");
    int value3 = search_record(&db, "Doe");

    printf("John is %d years old.\n", value1);
    printf("Jane is %d years old.\n", value2);
    printf("Doe is %d years old.\n", value3);

    return 0;
}