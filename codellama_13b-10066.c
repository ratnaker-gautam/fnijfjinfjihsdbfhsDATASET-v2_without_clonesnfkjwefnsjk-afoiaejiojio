//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: random
/*
 * Unique C Database Indexing System Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000

typedef struct {
    char name[50];
    int age;
    float height;
} Person;

Person records[MAX_RECORDS];
int num_records = 0;

void add_record(Person record) {
    records[num_records++] = record;
}

void display_all_records() {
    for (int i = 0; i < num_records; i++) {
        printf("%s, %d, %f\n", records[i].name, records[i].age, records[i].height);
    }
}

void search_by_name(char* name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0) {
            printf("Record found: %s, %d, %f\n", records[i].name, records[i].age, records[i].height);
            return;
        }
    }
    printf("Record not found\n");
}

void search_by_age(int age) {
    for (int i = 0; i < num_records; i++) {
        if (records[i].age == age) {
            printf("Record found: %s, %d, %f\n", records[i].name, records[i].age, records[i].height);
            return;
        }
    }
    printf("Record not found\n");
}

void search_by_height(float height) {
    for (int i = 0; i < num_records; i++) {
        if (records[i].height == height) {
            printf("Record found: %s, %d, %f\n", records[i].name, records[i].age, records[i].height);
            return;
        }
    }
    printf("Record not found\n");
}

int main() {
    Person record1 = {"Alice", 25, 1.6};
    Person record2 = {"Bob", 30, 1.8};
    Person record3 = {"Charlie", 35, 1.9};

    add_record(record1);
    add_record(record2);
    add_record(record3);

    display_all_records();

    search_by_name("Bob");
    search_by_age(30);
    search_by_height(1.9);

    return 0;
}