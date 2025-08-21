//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_ADDRESS_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} Record;

Record records[MAX_RECORDS];
int num_records = 0;

void add_record(char* name, char* address) {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }

    strcpy(records[num_records].name, name);
    strcpy(records[num_records].address, address);

    num_records++;
}

void print_records() {
    printf("Name\tAddress\n");
    for (int i = 0; i < num_records; i++) {
        printf("%s\t%s\n", records[i].name, records[i].address);
    }
}

void search_record(char* name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0) {
            printf("Record found:\n");
            printf("Name: %s\n", records[i].name);
            printf("Address: %s\n", records[i].address);
            return;
        }
    }

    printf("Record not found.\n");
}

int main() {
    add_record("John Doe", "123 Main St. Anytown, USA");
    add_record("Jane Smith", "456 Oak Ave. Anytown, USA");

    print_records();

    search_record("John Doe");
    search_record("Jane Smith");
    search_record("Bob Johnson");

    return 0;
}