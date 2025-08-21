//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 1024
#define MAX_NUM_RECORDS 1000
#define HASH_FUNCTION(key) (hash(key) % MAX_NUM_RECORDS)

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_NUM_RECORDS];
} Database;

unsigned int hash(char *key) {
    unsigned int hash = 0;
    int i = 0;
    while (key[i]) {
        hash = ((hash << 4) + key[i]) % 0x7FFFFFFF;
        i++;
    }
    return hash;
}

void init_database(Database *db) {
    for (int i = 0; i < MAX_NUM_RECORDS; i++) {
        db->records[i].key[0] = '\0';
        db->records[i].value[0] = '\0';
    }
}

int add_record(Database *db, char *key, char *value) {
    int index = HASH_FUNCTION(key);
    if (db->records[index].key[0] == '\0') {
        strcpy(db->records[index].key, key);
        strcpy(db->records[index].value, value);
        return 1;
    } else {
        return 0;
    }
}

int get_record(Database *db, char *key, char *value) {
    int index = HASH_FUNCTION(key);
    if (db->records[index].key[0]!= '\0' && strcmp(db->records[index].key, key) == 0) {
        strcpy(value, db->records[index].value);
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, "apple", "red");
    add_record(&db, "banana", "yellow");
    add_record(&db, "cherry", "red");

    char value[MAX_VALUE_LENGTH];
    get_record(&db, "apple", value);
    printf("apple = %s\n", value);

    get_record(&db, "orange", value);
    printf("orange = %s\n", value);

    return 0;
}