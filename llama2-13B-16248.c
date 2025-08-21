//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/mman.h>

#define MAX_RECORDS 10000
#define MAX_FIELDS 5

typedef struct {
    int id;
    char name[50];
    int age;
    float salary;
} record_t;

typedef struct {
    char filename[50];
    size_t records_count;
    record_t records[MAX_RECORDS];
} database_t;

void init_database(database_t *db) {
    srand(time(NULL));

    for (size_t i = 0; i < MAX_RECORDS; i++) {
        db->records[i].id = rand() % 100;
        snprintf(db->records[i].name, sizeof(db->records[i].name), "User %d", i);
        db->records[i].age = rand() % 50 + 1;
        db->records[i].salary = (float)rand() / RAND_MAX * 10000.0 + 1000.0;
    }

    db->records_count = MAX_RECORDS;
}

void print_record(const record_t *record) {
    printf("Record: id=%d, name='%s', age=%d, salary=%f\n",
           record->id, record->name, record->age, record->salary);
}

void search_record(database_t *db, int id) {
    for (size_t i = 0; i < db->records_count; i++) {
        if (db->records[i].id == id) {
            print_record(&db->records[i]);
            return;
        }
    }

    printf("Record not found\n");
}

void update_record(database_t *db, int id, char *name, int age, float salary) {
    for (size_t i = 0; i < db->records_count; i++) {
        if (db->records[i].id == id) {
            strcpy(db->records[i].name, name);
            db->records[i].age = age;
            db->records[i].salary = salary;
            break;
        }
    }
}

void insert_record(database_t *db, char *name, int age, float salary) {
    if (db->records_count == MAX_RECORDS) {
        printf("Database is full, cannot insert new record\n");
        return;
    }

    db->records[db->records_count].id = rand() % 100;
    snprintf(db->records[db->records_count].name, sizeof(db->records[db->records_count].name), "User %d", db->records_count);
    db->records[db->records_count].age = age;
    db->records[db->records_count].salary = salary;

    db->records_count++;
}

int main() {
    database_t db;

    init_database(&db);

    search_record(&db, 42);

    update_record(&db, 42, "Alice", 30, 5000.0);

    insert_record(&db, "Bob", 25, 3000.0);

    search_record(&db, 42);

    return 0;
}