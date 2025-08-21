//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_RECORDS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height;
} Record;

void add_record(Record *database, int num_records, char *name, int age, float height) {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    strncpy(database[num_records].name, name, MAX_NAME_LENGTH);
    database[num_records].age = age;
    database[num_records].height = height;

    num_records++;
}

void display_database(Record *database, int num_records) {
    printf("Name\tAge\tHeight\n");
    for (int i = 0; i < num_records; i++) {
        printf("%s\t%d\t%.2f\n", database[i].name, database[i].age, database[i].height);
    }
}

void search_database(Record *database, int num_records, char *name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Found record:\n");
            printf("Name: %s\n", database[i].name);
            printf("Age: %d\n", database[i].age);
            printf("Height: %.2f\n", database[i].height);
            return;
        }
    }

    printf("Record not found.\n");
}

int main() {
    Record database[MAX_RECORDS];
    int num_records = 0;

    add_record(database, num_records, "John Doe", 25, 180.5);
    add_record(database, num_records, "Jane Smith", 30, 165.3);

    display_database(database, num_records);

    search_database(database, num_records, "John Doe");

    return 0;
}