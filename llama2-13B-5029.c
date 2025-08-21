//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define MAX_RECORDS 50

struct record {
    char name[50];
    int age;
    char gender[5];
};

int main() {
    struct record records[DATABASE_SIZE];
    int i, j, k;
    char query[50];

    // Initialize the database with some sample records
    for (i = 0; i < DATABASE_SIZE; i++) {
        strcpy(records[i].name, "John");
        records[i].age = 30;
        strcpy(records[i].gender, "Male");
    }

    // Add some more records
    for (i = 0; i < 50; i++) {
        strcpy(records[i].name, "Jane");
        records[i].age = 25;
        strcpy(records[i].gender, "Female");
    }

    // Display the database contents
    for (i = 0; i < DATABASE_SIZE; i++) {
        printf("%d: %s, %d, %s\n", i, records[i].name, records[i].age, records[i].gender);
    }

    // Allow the user to search for records
    printf("Enter a query: ");
    fgets(query, 50, stdin);

    // Search the database for matching records
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strstr(records[i].name, query) != NULL) {
            printf("%d: %s, %d, %s\n", i, records[i].name, records[i].age, records[i].gender);
        }
    }

    return 0;
}