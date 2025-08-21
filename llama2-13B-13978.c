//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 5

typedef struct {
    char name[50];
    int age;
    float salary;
} record_t;

typedef struct {
    char name[50];
    int age;
    float salary;
} search_t;

record_t records[MAX_RECORDS];
int record_count = 0;

void insert_record(record_t *record) {
    if (record_count < MAX_RECORDS) {
        records[record_count] = *record;
        record_count++;
    }
}

void search_records(search_t *search) {
    int i;
    for (i = 0; i < record_count; i++) {
        if (strcmp(search->name, records[i].name) == 0) {
            printf("Found record: age=%d, salary=%f\n", records[i].age, records[i].salary);
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_RECORDS; i++) {
        record_t record;
        record.name[0] = 'A' + (rand() % 26);
        record.age = rand() % 100;
        record.salary = rand() * 1000.0;
        insert_record(&record);
    }

    search_t search;
    search.name[0] = 'A';
    search.age = 30;
    search_records(&search);

    return 0;
}