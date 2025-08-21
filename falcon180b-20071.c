//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 1000
#define MAX_RECORD_SIZE 100

typedef struct {
    char name[MAX_RECORD_SIZE];
    int age;
    char address[MAX_RECORD_SIZE];
} Record;

Record database[MAX_DATABASE_SIZE];
int current_record_count = 0;

void add_record(char* name, int age, char* address) {
    if (current_record_count >= MAX_DATABASE_SIZE) {
        printf("Error: Database is full!\n");
        return;
    }

    strcpy(database[current_record_count].name, name);
    database[current_record_count].age = age;
    strcpy(database[current_record_count].address, address);

    current_record_count++;
}

void display_records() {
    printf("Name\tAge\tAddress\n");
    for (int i = 0; i < current_record_count; i++) {
        printf("%s\t%d\t%s\n", database[i].name, database[i].age, database[i].address);
    }
}

void search_record(char* name) {
    for (int i = 0; i < current_record_count; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Record found:\n");
            printf("Name: %s\n", database[i].name);
            printf("Age: %d\n", database[i].age);
            printf("Address: %s\n", database[i].address);
        }
    }
}

int main() {
    add_record("John Doe", 25, "123 Main St. ");
    add_record("Jane Smith", 30, "456 Oak Ave. ");
    add_record("Bob Johnson", 40, "789 Maple St. ");

    display_records();

    search_record("Jane Smith");

    return 0;
}