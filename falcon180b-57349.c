//Falcon-180B DATASET v1.0 Category: Data mining ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    char *name;
    int age;
    float salary;
} Employee;

Employee data[MAX_ROWS];
int num_rows = 0;
int num_cols = 3;

void add_data(char *name, int age, float salary) {
    if (num_rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        exit(1);
    }
    data[num_rows].name = strdup(name);
    data[num_rows].age = age;
    data[num_rows].salary = salary;
    num_rows++;
}

void print_data() {
    printf("Name\tAge\tSalary\n");
    for (int i = 0; i < num_rows; i++) {
        printf("%s\t%d\t%.2f\n", data[i].name, data[i].age, data[i].salary);
    }
}

void filter_data(char *criteria) {
    int num_matches = 0;
    printf("Filtering data...\n");
    for (int i = 0; i < num_rows; i++) {
        if (strcmp(data[i].name, criteria) == 0) {
            printf("%s\n", data[i].name);
            num_matches++;
        }
    }
    if (num_matches == 0) {
        printf("No matches found.\n");
    }
}

void sort_data(char *column) {
    printf("Sorting data by %s...\n", column);
    for (int i = 0; i < num_rows - 1; i++) {
        for (int j = i + 1; j < num_rows; j++) {
            if (strcmp(data[i].name, data[j].name) > 0) {
                Employee temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
}

int main() {
    add_data("John Doe", 25, 50000.00);
    add_data("Jane Smith", 30, 60000.00);
    add_data("Bob Johnson", 40, 70000.00);
    add_data("Alice Brown", 35, 65000.00);
    add_data("Charlie Green", 28, 55000.00);
    print_data();
    filter_data("Jane");
    filter_data("Charlie");
    sort_data("Age");
    print_data();
    return 0;
}