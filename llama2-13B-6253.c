//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_RECORDS 100
#define MAX_NAME_LEN 20

// Structure to store customer records
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char address[50];
} customer_record;

// Function to insert a new customer record
void insert_record(customer_record *arr, int num_records, char *name, int age, char *address) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(arr[i].name, name) == 0) {
            printf("Record already exists! Skipping...\n");
            return;
        }
    }
    strcpy(arr[i].name, name);
    arr[i].age = age;
    strcpy(arr[i].address, address);
    num_records++;
}

// Function to search for a customer record
int search_record(customer_record *arr, int num_records, char *name) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(arr[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display all customer records
void display_records(customer_record *arr, int num_records) {
    int i;
    for (i = 0; i < num_records; i++) {
        printf("%d. %s (%d) - %s\n", i + 1, arr[i].name, arr[i].age, arr[i].address);
    }
}

int main() {
    // Array to store customer records
    customer_record arr[MAX_RECORDS];
    int num_records = 0;

    // Insert records
    insert_record(arr, num_records, "John Doe", 25, "123 Main St");
    insert_record(arr, num_records, "Jane Doe", 30, "456 Elm St");
    insert_record(arr, num_records, "Bob Smith", 40, "789 Oak St");

    // Search for a record
    int found = search_record(arr, num_records, "John Doe");
    if (found != -1) {
        printf("Found record: %d\n", found);
    } else {
        printf("Record not found\n");
    }

    // Display all records
    display_records(arr, num_records);

    return 0;
}