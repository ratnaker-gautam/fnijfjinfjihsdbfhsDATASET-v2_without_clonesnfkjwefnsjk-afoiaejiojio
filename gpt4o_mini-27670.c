//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LENGTH 50
#define MAX_INDEX_LENGTH 20

typedef struct {
    char name[MAX_FIELD_LENGTH];
    int age;
    char city[MAX_FIELD_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

typedef struct {
    char field[MAX_FIELD_LENGTH];
    int index[MAX_RECORDS];
    int index_count;
} Index;

Database db;
Index name_index, city_index;

void init_database() {
    db.count = 0;
}

void add_record(const char *name, int age, const char *city) {
    if (db.count < MAX_RECORDS) {
        strncpy(db.records[db.count].name, name, MAX_FIELD_LENGTH);
        db.records[db.count].age = age;
        strncpy(db.records[db.count].city, city, MAX_FIELD_LENGTH);
        db.count++;
    } else {
        printf("Database is full, unable to add new record.\n");
    }
}

void create_index(const char *field) {
    if (strcmp(field, "name") == 0) {
        strcpy(name_index.field, field);
        name_index.index_count = 0;
        for (int i = 0; i < db.count; i++) {
            name_index.index[name_index.index_count++] = i;
        }
    } else if (strcmp(field, "city") == 0) {
        strcpy(city_index.field, field);
        city_index.index_count = 0;
        for (int i = 0; i < db.count; i++) {
            city_index.index[city_index.index_count++] = i;
        }
    } else {
        printf("Field '%s' is not indexable.\n", field);
    }
}

void search_by_index(const char *field, const char *value) {
    printf("Search result for field: %s, value: %s\n", field, value);
    if (strcmp(field, "name") == 0) {
        for (int i = 0; i < name_index.index_count; i++) {
            int record_index = name_index.index[i];
            if (strcmp(db.records[record_index].name, value) == 0) {
                printf("Record found - Name: %s, Age: %d, City: %s\n", 
                        db.records[record_index].name, 
                        db.records[record_index].age, 
                        db.records[record_index].city);
            }
        }
    } else if (strcmp(field, "city") == 0) {
        for (int i = 0; i < city_index.index_count; i++) {
            int record_index = city_index.index[i];
            if (strcmp(db.records[record_index].city, value) == 0) {
                printf("Record found - Name: %s, Age: %d, City: %s\n", 
                        db.records[record_index].name, 
                        db.records[record_index].age, 
                        db.records[record_index].city);
            }
        }
    } else {
        printf("Field '%s' is not indexed.\n", field);
    }
}

void display_records() {
    printf("Displaying all records:\n");
    for (int i = 0; i < db.count; i++) {
        printf("Record %d - Name: %s, Age: %d, City: %s\n",
                i + 1, db.records[i].name, db.records[i].age, db.records[i].city);
    }
}

int main() {
    init_database();
    
    add_record("Alice", 30, "New York");
    add_record("Bob", 25, "Los Angeles");
    add_record("Charlie", 35, "Chicago");
    add_record("Alice", 29, "San Francisco");

    create_index("name");
    create_index("city");
    
    display_records();

    search_by_index("name", "Alice");
    search_by_index("city", "Los Angeles");

    return 0;
}