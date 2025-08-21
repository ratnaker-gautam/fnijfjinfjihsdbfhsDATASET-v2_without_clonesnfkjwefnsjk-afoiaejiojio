//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELD_SIZE 50

typedef struct {
    char *field1;
    char *field2;
    char *field3;
} Record;

Record database[MAX_RECORDS];
int num_records = 0;

int add_record(char *field1, char *field2, char *field3) {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return -1;
    }

    Record *new_record = &database[num_records];
    new_record->field1 = strdup(field1);
    new_record->field2 = strdup(field2);
    new_record->field3 = strdup(field3);

    num_records++;
    return 0;
}

int search_record(char *field1) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(database[i].field1, field1) == 0) {
            printf("Record found:\n");
            printf("Field1: %s\n", database[i].field1);
            printf("Field2: %s\n", database[i].field2);
            printf("Field3: %s\n", database[i].field3);
            return 0;
        }
    }
    printf("Record not found.\n");
    return -1;
}

int delete_record(char *field1) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(database[i].field1, field1) == 0) {
            free(database[i].field1);
            free(database[i].field2);
            free(database[i].field3);
            memset(&database[i], 0, sizeof(Record));
            num_records--;
            return 0;
        }
    }
    printf("Record not found.\n");
    return -1;
}

int main() {
    add_record("John Doe", "123 Main St.", "555-1234");
    add_record("Jane Smith", "456 Elm St.", "555-5678");

    search_record("John Doe");
    search_record("Jane Smith");

    delete_record("John Doe");

    search_record("John Doe");

    return 0;
}