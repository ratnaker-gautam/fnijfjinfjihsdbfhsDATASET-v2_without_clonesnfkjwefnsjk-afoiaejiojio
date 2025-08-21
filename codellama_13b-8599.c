//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: Linus Torvalds
/*
 * This is a C Database Indexing System example program in a Linus Torvalds style
 * It demonstrates how to create a simple database with indexes and perform
 * basic operations on the data.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_KEY_SIZE 32
#define MAX_DATA_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char data[MAX_DATA_SIZE];
} record_t;

record_t records[MAX_RECORDS];
int record_count = 0;

void add_record(char *key, char *data) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (records[i].key[0] == 0) {
            strcpy(records[i].key, key);
            strcpy(records[i].data, data);
            record_count++;
            break;
        }
    }
}

void print_record(int index) {
    printf("Key: %s, Data: %s\n", records[index].key, records[index].data);
}

void print_all_records() {
    int i;
    for (i = 0; i < record_count; i++) {
        print_record(i);
    }
}

void update_record(int index, char *data) {
    strcpy(records[index].data, data);
}

void delete_record(int index) {
    memset(&records[index], 0, sizeof(record_t));
    record_count--;
}

void print_index(int index) {
    printf("Record %d:\n", index);
    print_record(index);
}

void print_all_indices() {
    int i;
    for (i = 0; i < record_count; i++) {
        print_index(i);
    }
}

int main() {
    add_record("key1", "data1");
    add_record("key2", "data2");
    add_record("key3", "data3");

    print_all_records();

    update_record(1, "new data2");
    print_all_records();

    delete_record(2);
    print_all_records();

    print_all_indices();

    return 0;
}