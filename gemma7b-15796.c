//Gemma-7B DATASET v1.0 Category: Database querying ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUERY_LENGTH 1024

typedef struct Employee {
    char name[256];
    int age;
    double salary;
} Employee;

Employee employees[1000];

void query_employees(char *query) {
    char *words[MAX_QUERY_LENGTH];
    int num_words = 0;

    // Tokenize the query
    words[num_words++] = strtok(query, " ");
    while (words[num_words - 1] != NULL) {
        words[num_words++] = strtok(NULL, " ");
    }

    // Filter employees
    for (int i = 0; i < 1000; i++) {
        int match = 1;
        for (int j = 0; words[j] != NULL && match; j++) {
            if (strcmp(employees[i].name, words[j]) != 0) {
                match = 0;
            }
        }

        // Print matching employees
        if (match) {
            printf("%s (%d) - Salary: $%.2lf\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }
}

int main() {
    char query[MAX_QUERY_LENGTH];

    // Get the query
    printf("Enter a query: ");
    fgets(query, MAX_QUERY_LENGTH, stdin);

    // Query employees
    query_employees(query);

    return 0;
}