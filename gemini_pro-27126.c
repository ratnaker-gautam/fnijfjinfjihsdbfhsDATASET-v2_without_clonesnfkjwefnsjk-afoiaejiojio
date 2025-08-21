//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LEN 25

struct record {
    char name[MAX_FIELD_LEN];
    char occupation[MAX_FIELD_LEN];
    char location[MAX_FIELD_LEN];
    int age;
};

struct database {
    struct record records[MAX_RECORDS];
    int num_records;
};

void insert_record(struct database *db, struct record *record) {
    db->records[db->num_records] = *record;
    db->num_records++;
}

void print_record(struct record *record) {
    printf("Name: %s\n", record->name);
    printf("Occupation: %s\n", record->occupation);
    printf("Location: %s\n", record->location);
    printf("Age: %d\n", record->age);
}

void print_database(struct database *db) {
    for (int i = 0; i < db->num_records; i++) {
        print_record(&db->records[i]);
        printf("\n");
    }
}

int main() {
    struct database db;
    db.num_records = 0;

    // Insert some sample records
    struct record record1 = {"Alice", "Hacker", "Neo-Tokyo", 25};
    insert_record(&db, &record1);
    struct record record2 = {"Bob", "Cyberpunk", "Night City", 30};
    insert_record(&db, &record2);
    struct record record3 = {"Carol", "Netrunner", "Denver", 28};
    insert_record(&db, &record3);

    // Print the database
    print_database(&db);

    return 0;
}