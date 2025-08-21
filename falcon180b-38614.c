//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    char address[MAX_SIZE];
    char phone[MAX_SIZE];
} Record;

void create_records(Record* records, int num_records) {
    for (int i = 0; i < num_records; i++) {
        sprintf(records[i].name, "Name %d", i + 1);
        sprintf(records[i].address, "Address %d", i + 1);
        sprintf(records[i].phone, "Phone %d", i + 1);
    }
}

void print_records(Record* records, int num_records) {
    for (int i = 0; i < num_records; i++) {
        printf("Name: %s\nAddress: %s\nPhone: %s\n\n", records[i].name, records[i].address, records[i].phone);
    }
}

int compare_names(const void* a, const void* b) {
    Record* record_a = (Record*)a;
    Record* record_b = (Record*)b;
    return strcmp(record_a->name, record_b->name);
}

int compare_addresses(const void* a, const void* b) {
    Record* record_a = (Record*)a;
    Record* record_b = (Record*)b;
    return strcmp(record_a->address, record_b->address);
}

int compare_phones(const void* a, const void* b) {
    Record* record_a = (Record*)a;
    Record* record_b = (Record*)b;
    return strcmp(record_a->phone, record_b->phone);
}

void sort_records(Record* records, int num_records, int (*comparator)(const void*, const void*)) {
    qsort(records, num_records, sizeof(Record), comparator);
}

int main() {
    Record records[MAX_SIZE];
    int num_records = 10;

    create_records(records, num_records);
    printf("Unsorted records:\n");
    print_records(records, num_records);

    sort_records(records, num_records, compare_names);
    printf("Records sorted by name:\n");
    print_records(records, num_records);

    sort_records(records, num_records, compare_addresses);
    printf("Records sorted by address:\n");
    print_records(records, num_records);

    sort_records(records, num_records, compare_phones);
    printf("Records sorted by phone:\n");
    print_records(records, num_records);

    return 0;
}