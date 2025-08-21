//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define MAX_RECORDS 50

typedef struct {
    int id;
    char name[50];
    char email[50];
} record_t;

record_t records[DATABASE_SIZE];
int record_count = 0;

void init_database(void) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        records[i].id = i % 10;
        sprintf(records[i].name, "User %d", i);
        sprintf(records[i].email, "user%d@example.com", i);
    }
}

int insert_record(record_t *record) {
    if (record_count == DATABASE_SIZE) {
        printf("Database is full! Sorry, cannot insert more records.\n");
        return 1;
    }

    record_count++;
    memcpy(&records[record_count], record, sizeof(record_t));
    return 0;
}

int search_record(int id) {
    int i;
    for (i = 0; i < record_count; i++) {
        if (records[i].id == id) {
            printf("Found record with ID %d and name %s\n", id, records[i].name);
            return 1;
        }
    }

    printf("Record not found\n");
    return 0;
}

int update_record(int id, char *name, char *email) {
    int i;
    for (i = 0; i < record_count; i++) {
        if (records[i].id == id) {
            strcpy(records[i].name, name);
            strcpy(records[i].email, email);
            printf("Record updated successfully\n");
            return 1;
        }
    }

    printf("Record not found\n");
    return 0;
}

int delete_record(int id) {
    int i;
    for (i = 0; i < record_count; i++) {
        if (records[i].id == id) {
            memmove(&records[i], &records[i+1], sizeof(record_t) * (record_count - i - 1));
            record_count--;
            printf("Record deleted successfully\n");
            return 1;
        }
    }

    printf("Record not found\n");
    return 0;
}

int main() {
    srand(time(NULL));
    init_database();

    record_t record;
    record.id = 5;
    record.name[0] = 'A';
    record.email[0] = 'a';

    if (insert_record(&record)) {
        printf("Insertion failed\n");
        return 1;
    }

    if (search_record(5)) {
        printf("Record found\n");
    } else {
        printf("Record not found\n");
    }

    if (update_record(5, "B", "b")) {
        printf("Update successful\n");
    } else {
        printf("Update failed\n");
    }

    if (delete_record(5)) {
        printf("Deletion successful\n");
    } else {
        printf("Deletion failed\n");
    }

    return 0;
}