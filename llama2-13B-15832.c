//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LEN 20
#define MAX_AGE 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} record_t;

record_t records[MAX_RECORDS];
int num_records = 0;

void insert_record(record_t *new_record) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, new_record->name) > 0) {
            break;
        }
    }
    memmove(&records[i + 1], &records[i], (num_records - i) * sizeof(record_t));
    records[i] = *new_record;
    num_records++;
}

void print_records() {
    int i;
    for (i = 0; i < num_records; i++) {
        printf("%s %d\n", records[i].name, records[i].age);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_RECORDS; i++) {
        record_t new_record;
        new_record.name[0] = 'A' + (rand() % 26);
        new_record.age = rand() % 100;
        insert_record(&new_record);
    }

    print_records();

    return 0;
}