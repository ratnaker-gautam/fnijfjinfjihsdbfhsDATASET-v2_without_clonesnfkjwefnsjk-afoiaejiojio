//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROWS 100
#define MAX_COLUMNS 10

typedef struct {
    char name[50];
    int age;
    char address[100];
    char phone[20];
} Record;

typedef struct {
    Record records[MAX_ROWS];
    int num_rows;
} Database;

void init_database(Database* db) {
    db->num_rows = 0;
}

void add_record(Database* db, Record record) {
    if (db->num_rows < MAX_ROWS) {
        strcpy(db->records[db->num_rows].name, record.name);
        db->records[db->num_rows].age = record.age;
        strcpy(db->records[db->num_rows].address, record.address);
        strcpy(db->records[db->num_rows].phone, record.phone);
        db->num_rows++;
    } else {
        printf("Database is full\n");
    }
}

void print_records(Database* db) {
    if (db->num_rows > 0) {
        printf("Records in the database:\n");
        for (int i = 0; i < db->num_rows; i++) {
            printf("Name: %s, Age: %d, Address: %s, Phone: %s\n", db->records[i].name, db->records[i].age, db->records[i].address, db->records[i].phone);
        }
    } else {
        printf("Database is empty\n");
    }
}

int main() {
    srand(time(NULL));

    Database db;
    init_database(&db);

    int num_records;
    printf("Enter the number of records to add: ");
    scanf("%d", &num_records);

    Record record;
    for (int i = 0; i < num_records; i++) {
        printf("Enter the name: ");
        scanf("%s", record.name);

        printf("Enter the age: ");
        scanf("%d", &record.age);

        printf("Enter the address: ");
        scanf("%s", record.address);

        printf("Enter the phone number: ");
        scanf("%s", record.phone);

        add_record(&db, record);
    }

    print_records(&db);

    return 0;
}