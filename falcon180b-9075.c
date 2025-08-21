//Falcon-180B DATASET v1.0 Category: Database querying ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_COLUMNS 10
#define MAX_COLUMN_NAME_LENGTH 50
#define MAX_COLUMN_VALUE_LENGTH 100

typedef struct {
    char column_name[MAX_COLUMN_NAME_LENGTH];
    char column_value[MAX_COLUMN_VALUE_LENGTH];
} Record;

int main() {
    // Initialize the database with some records
    Record records[MAX_RECORDS] = {
        {"id", "1"},
        {"name", "John"},
        {"age", "30"},
        {"city", "New York"}
    };
    int num_records = sizeof(records) / sizeof(Record);

    // Print the database
    printf("Database:\n");
    for (int i = 0; i < num_records; i++) {
        printf("%s = %s\n", records[i].column_name, records[i].column_value);
    }

    // Query the database for a specific record
    char query_column_name[MAX_COLUMN_NAME_LENGTH];
    char query_column_value[MAX_COLUMN_VALUE_LENGTH];
    printf("\nEnter the column name to query: ");
    scanf("%s", query_column_name);
    printf("Enter the value to query: ");
    scanf("%s", query_column_value);

    int query_result_count = 0;
    for (int i = 0; i < num_records; i++) {
        if (strcmp(query_column_name, records[i].column_name) == 0 &&
            strcmp(query_column_value, records[i].column_value) == 0) {
            printf("Query result: %s = %s\n", records[i].column_name, records[i].column_value);
            query_result_count++;
        }
    }
    if (query_result_count == 0) {
        printf("No query results found.\n");
    }

    return 0;
}