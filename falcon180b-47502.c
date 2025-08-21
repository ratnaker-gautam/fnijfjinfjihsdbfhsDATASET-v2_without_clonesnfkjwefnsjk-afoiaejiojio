//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 100
#define MAX_VAL_LEN 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_RECS 100000

typedef struct {
    char key[MAX_KEY_LEN];
    char val[MAX_VAL_LEN];
} Record;

typedef struct {
    Record recs[MAX_NUM_RECS];
    int num_recs;
} Database;

void init_database(Database* db) {
    db->num_recs = 0;
}

int add_record(Database* db, char* key, char* val) {
    if (db->num_recs >= MAX_NUM_RECS) {
        printf("Error: Database is full.\n");
        return -1;
    }

    Record* rec = &db->recs[db->num_recs];
    strcpy(rec->key, key);
    strcpy(rec->val, val);

    db->num_recs++;

    return 0;
}

int search_record(Database* db, char* key, char* val) {
    int i;

    for (i = 0; i < db->num_recs; i++) {
        if (strcmp(db->recs[i].key, key) == 0) {
            strcpy(val, db->recs[i].val);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

void print_database(Database* db) {
    int i;

    for (i = 0; i < db->num_recs; i++) {
        printf("%s -> %s\n", db->recs[i].key, db->recs[i].val);
    }
}

int main() {
    Database db;

    init_database(&db);

    add_record(&db, "apple", "fruit");
    add_record(&db, "banana", "fruit");
    add_record(&db, "carrot", "vegetable");
    add_record(&db, "durian", "fruit");

    print_database(&db);

    char search_key[MAX_KEY_LEN];
    char search_val[MAX_VAL_LEN];

    printf("Enter search key: ");
    scanf("%s", search_key);

    if (search_record(&db, search_key, search_val) == 0) {
        printf("Value: %s\n", search_val);
    }

    return 0;
}