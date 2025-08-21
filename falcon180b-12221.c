//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 200
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} record_t;

record_t record_list[MAX_NUM_KEYS];
int num_records = 0;

void add_record(char* key, char* value) {
    if (num_records >= MAX_NUM_KEYS) {
        printf("Max number of records reached!\n");
        return;
    }

    strcpy(record_list[num_records].key, key);
    strcpy(record_list[num_records].value, value);
    num_records++;
}

void search_record(char* key) {
    int i;

    for (i = 0; i < num_records; i++) {
        if (strcmp(record_list[i].key, key) == 0) {
            printf("Value: %s\n", record_list[i].value);
            return;
        }
    }

    printf("Record not found!\n");
}

int main() {
    add_record("John", "Doe");
    add_record("Jane", "Doe");
    add_record("Bob", "Smith");

    search_record("John");
    search_record("Jane");
    search_record("Bob");
    search_record("Alice");

    return 0;
}