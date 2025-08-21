//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_KEY_SIZE 10

typedef struct {
    char key[MAX_KEY_SIZE];
    int value;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

int find_record(Database *db, char *key) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void insert_record(Database *db, char *key, int value) {
    int index = find_record(db, key);
    if (index != -1) {
        db->records[index].value = value;
    } else {
        if (db->num_records < MAX_RECORDS) {
            strcpy(db->records[db->num_records].key, key);
            db->records[db->num_records].value = value;
            db->num_records++;
        } else {
            printf("Database is full.\n");
        }
    }
}

void delete_record(Database *db, char *key) {
    int index = find_record(db, key);
    if (index != -1) {
        db->num_records--;
        for (int i = index; i < db->num_records; i++) {
            db->records[i] = db->records[i + 1];
        }
    } else {
        printf("Record not found.\n");
    }
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_records; i++) {
        printf("%s: %d\n", db->records[i].key, db->records[i].value);
    }
}

int main() {
    Database db;
    db.num_records = 0;

    insert_record(&db, "apple", 10);
    insert_record(&db, "banana", 20);
    insert_record(&db, "orange", 30);

    print_database(&db);

    delete_record(&db, "orange");
    print_database(&db);

    insert_record(&db, "orange", 40);
    print_database(&db);

    return 0;
}