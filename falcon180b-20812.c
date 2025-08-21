//Falcon-180B DATASET v1.0 Category: Database querying ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 500

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

Record database[100];
int num_records = 0;

void add_record(char* name, char* value) {
    if (num_records >= 100) {
        printf("Database is full!\n");
        return;
    }
    strcpy(database[num_records].name, name);
    strcpy(database[num_records].value, value);
    num_records++;
}

void print_records() {
    printf("Name\tValue\n");
    for (int i = 0; i < num_records; i++) {
        printf("%s\t%s\n", database[i].name, database[i].value);
    }
}

void search_record(char* name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Record found:\n");
            printf("Name: %s\n", database[i].name);
            printf("Value: %s\n", database[i].value);
            return;
        }
    }
    printf("Record not found.\n");
}

int main() {
    add_record("John", "25");
    add_record("Jane", "30");
    add_record("Bob", "40");
    print_records();
    search_record("Bob");
    return 0;
}