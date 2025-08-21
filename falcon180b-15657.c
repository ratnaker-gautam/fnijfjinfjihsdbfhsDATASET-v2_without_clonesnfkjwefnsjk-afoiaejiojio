//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char address[MAX_NAME_LEN];
    int phone_number;
} Record;

void generate_random_data(Record* records, int num_records) {
    srand(time(NULL));

    for (int i = 0; i < num_records; i++) {
        strcpy(records[i].name, "Name ");
        records[i].name[6] = '0' + i % 10;
        records[i].age = rand() % 100;
        strcpy(records[i].address, "Address ");
        records[i].address[9] = '0' + i % 10;
        records[i].phone_number = rand() % 100000;
    }
}

void sort_records_by_age(Record* records, int num_records) {
    for (int i = 0; i < num_records - 1; i++) {
        for (int j = i + 1; j < num_records; j++) {
            if (records[i].age > records[j].age) {
                Record temp = records[i];
                records[i] = records[j];
                records[j] = temp;
            }
        }
    }
}

void print_records(Record* records, int num_records) {
    for (int i = 0; i < num_records; i++) {
        printf("Name: %s\nAge: %d\nAddress: %s\nPhone Number: %d\n\n",
               records[i].name, records[i].age, records[i].address, records[i].phone_number);
    }
}

int main() {
    Record records[MAX_RECORDS];
    int num_records = rand() % MAX_RECORDS + 1;

    generate_random_data(records, num_records);
    sort_records_by_age(records, num_records);
    print_records(records, num_records);

    return 0;
}