//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100

typedef struct {
    char name[20];
    int age;
    float height;
} Record;

void print_record(Record record) {
    printf("Name: %s\n", record.name);
    printf("Age: %d\n", record.age);
    printf("Height: %f\n", record.height);
}

void add_record(Record records[], int *num_records, Record new_record) {
    if (*num_records < MAX_RECORDS) {
        records[*num_records] = new_record;
        (*num_records)++;
    }
}

void remove_record(Record records[], int *num_records, int index) {
    if (index >= 0 && index < *num_records) {
        for (int i = index; i < *num_records - 1; i++) {
            records[i] = records[i + 1];
        }
        (*num_records)--;
    }
}

void update_record(Record records[], int *num_records, int index, Record new_record) {
    if (index >= 0 && index < *num_records) {
        records[index] = new_record;
    }
}

int find_record(Record records[], int *num_records, char *name) {
    for (int i = 0; i < *num_records; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Record records[MAX_RECORDS];
    int num_records = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_RECORDS; i++) {
        strcpy(records[i].name, "Person");
        records[i].age = rand() % 100 + 1;
        records[i].height = rand() % 100 + 1;
    }

    print_record(records[0]);
    print_record(records[1]);
    print_record(records[2]);

    add_record(records, &num_records, (Record){ "John", 30, 180 });
    add_record(records, &num_records, (Record){ "Jane", 25, 160 });
    add_record(records, &num_records, (Record){ "Bob", 40, 190 });

    remove_record(records, &num_records, 1);
    update_record(records, &num_records, 2, (Record){ "Bob", 45, 195 });

    printf("Record at index 0: ");
    print_record(records[0]);

    printf("Record at index 1: ");
    print_record(records[1]);

    printf("Record at index 2: ");
    print_record(records[2]);

    printf("Index of record with name 'Jane': %d\n", find_record(records, &num_records, "Jane"));

    return 0;
}