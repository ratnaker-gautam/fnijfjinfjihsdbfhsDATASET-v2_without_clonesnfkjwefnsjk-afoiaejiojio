//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 50

typedef struct record {
    char name[20];
    int age;
    char address[30];
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
        db->records[i].address[0] = '\0';
    }
    db->capacity = DATABASE_SIZE;
}

void insert_record(database_t *db, char *name, int age, char *address) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (db->records[i].name[0] == '\0') {
            strcpy(db->records[i].name, name);
            db->records[i].age = age;
            strcpy(db->records[i].address, address);
            break;
        }
    }
    if (i == DATABASE_SIZE) {
        printf("Database is full, cannot insert new record\n");
    }
}

void retrieve_record(database_t *db, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (!strcmp(db->records[i].name, name)) {
            printf("Name: %s, Age: %d, Address: %s\n", db->records[i].name, db->records[i].age, db->records[i].address);
            break;
        }
    }
    if (i == DATABASE_SIZE) {
        printf("Record not found\n");
    }
}

void update_record(database_t *db, char *name, int age, char *address) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (!strcmp(db->records[i].name, name)) {
            strcpy(db->records[i].address, address);
            db->records[i].age = age;
            break;
        }
    }
    if (i == DATABASE_SIZE) {
        printf("Record not found\n");
    }
}

void delete_record(database_t *db, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (!strcmp(db->records[i].name, name)) {
            break;
        }
    }
    if (i == DATABASE_SIZE) {
        printf("Record not found\n");
    } else {
        memset(db->records[i].name, 0, strlen(db->records[i].name));
        db->records[i].age = 0;
        db->records[i].address[0] = '\0';
    }
}

int main() {
    database_t db;
    char name[20];
    int age;
    char address[30];

    srand(time(NULL));

    init_database(&db);

    for (int i = 0; i < 10; i++) {
        printf("Insert record: ");
        fgets(name, 20, stdin);
        scanf("%d", &age);
        fgets(address, 30, stdin);
        insert_record(&db, name, age, address);
    }

    for (int i = 0; i < 10; i++) {
        retrieve_record(&db, name);
    }

    for (int i = 0; i < 10; i++) {
        update_record(&db, name, age, address);
    }

    for (int i = 0; i < 10; i++) {
        delete_record(&db, name);
    }

    return 0;
}