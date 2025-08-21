//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_RECORDS 1000
#define MAX_INDEX_LENGTH 200

typedef struct {
    char key[MAX_KEY_LENGTH];
    int record_index;
} IndexEntry;

typedef struct {
    char data[MAX_RECORDS][MAX_KEY_LENGTH];
    int num_records;
    IndexEntry index[MAX_RECORDS];
} Database;

void create_database(Database* db) {
    db->num_records = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        db->index[i].record_index = -1;
    }
}

int add_record(Database* db, char* key, char* data) {
    if (db->num_records == MAX_RECORDS) {
        printf("Error: database is full.\n");
        return -1;
    }

    int index = db->num_records;
    strcpy(db->data[index], key);
    strcpy(db->data[index + 1], data);

    db->num_records++;

    return index;
}

int search_record(Database* db, char* key) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->data[i], key) == 0) {
            return i;
        }
    }

    return -1;
}

void build_index(Database* db) {
    for (int i = 0; i < db->num_records; i++) {
        IndexEntry* entry = &db->index[i];
        entry->key[0] = '\0';
        strcat(entry->key, db->data[i]);

        int j = strlen(entry->key);
        while (j < MAX_KEY_LENGTH) {
            strcat(entry->key, " ");
            j++;
        }
    }
}

int main() {
    Database db;
    create_database(&db);

    int record_index = add_record(&db, "John Smith", "123 Main St");
    int index_index = search_record(&db, "John Smith");
    db.index[index_index].record_index = record_index;

    build_index(&db);

    char search_key[MAX_KEY_LENGTH];
    printf("Enter a search key: ");
    scanf("%s", search_key);

    int index_index_2 = search_record(&db, search_key);
    if (index_index_2 == -1) {
        printf("Record not found.\n");
    } else {
        printf("Record found at index %d.\n", index_index_2);
    }

    return 0;
}