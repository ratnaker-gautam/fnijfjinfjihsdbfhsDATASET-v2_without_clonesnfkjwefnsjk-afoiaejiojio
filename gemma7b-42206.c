//Gemma-7B DATASET v1.0 Category: Database querying ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096

typedef struct Record {
    char name[256];
    int age;
    double salary;
} Record;

Record records[1000];

int main() {
    int i = 0;
    char query[BUFFER_SIZE];

    // Inserting records
    for (i = 0; i < 10; i++) {
        records[i].name[0] = 'A' + i;
        records[i].age = 20 + i;
        records[i].salary = 100000 + i;
    }

    // Querying records
    printf("Enter your query: ");
    scanf("%s", query);

    // Processing the query
    int result = queryRecords(query);

    // Displaying results
    if (result) {
        printf("Results:\n");
        for (i = 0; i < 10; i++) {
            printf("%s, %d, %.2lf\n", records[i].name, records[i].age, records[i].salary);
        }
    } else {
        printf("No results found.\n");
    }

    return 0;
}

int queryRecords(char *query) {
    int i = 0;
    char *token;
    char *nameSearch;
    int ageSearch;
    double salarySearch;

    // Tokenizing the query
    token = strtok(query, " ");

    // Searching for name
    nameSearch = strtok(token, "=");
    if (strcmp(nameSearch, "name") == 0) {
        token = strtok(NULL, " ");
        nameSearch = strtok(token, "=");
        for (i = 0; i < 10; i++) {
            if (strcmp(nameSearch, records[i].name) == 0) {
                return 1;
            }
        }
    }

    // Searching for age
    token = strtok(NULL, " ");
    ageSearch = atoi(strtok(token, "="));
    if (ageSearch != 0) {
        for (i = 0; i < 10; i++) {
            if (records[i].age == ageSearch) {
                return 1;
            }
        }
    }

    // Searching for salary
    token = strtok(NULL, " ");
    salarySearch = atof(strtok(token, "="));
    if (salarySearch != 0) {
        for (i = 0; i < 10; i++) {
            if (records[i].salary == salarySearch) {
                return 1;
            }
        }
    }

    return 0;
}