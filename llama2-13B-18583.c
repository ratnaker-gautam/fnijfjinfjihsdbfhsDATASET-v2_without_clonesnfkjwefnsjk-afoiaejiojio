//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 20
#define MAX_AGE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} record_t;

record_t records[MAX_RECORDS];
int num_records = 0;

void add_record(record_t *new_record) {
    if (num_records >= MAX_RECORDS) {
        printf("Database is full! Cannot add any more records.\n");
        return;
    }

    strcpy(records[num_records].name, new_record->name);
    records[num_records].age = new_record->age;
    num_records++;
}

void display_records() {
    printf("Records:\n");
    for (int i = 0; i < num_records; i++) {
        printf("%d. %s (%d)\n", i + 1, records[i].name, records[i].age);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        record_t new_record;
        new_record.name[0] = 'A' + (rand() % 26);
        new_record.age = rand() % 100 + 1;

        add_record(&new_record);
    }

    display_records();

    return 0;
}