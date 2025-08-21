//LLAMA2-13B DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 1000
#define M 100

struct employee {
    char name[50];
    int age;
    double salary;
};

struct employee data[N] = {
    {"John", 30, 50000.0},
    {"Jane", 25, 40000.0},
    {"Bob", 40, 60000.0},
    {"Alice", 28, 45000.0},
    {"Mike", 35, 55000.0},
    {"Sarah", 22, 30000.0}
};

int main() {
    int i, j, k;
    double avg_salary, max_salary, min_salary;
    struct employee *emp;

    // Calculate average salary
    avg_salary = 0;
    for (i = 0; i < N; i++) {
        avg_salary += data[i].salary;
    }
    avg_salary /= N;

    // Calculate maximum salary
    max_salary = data[0].salary;
    for (i = 1; i < N; i++) {
        if (data[i].salary > max_salary) {
            max_salary = data[i].salary;
        }
    }

    // Calculate minimum salary
    min_salary = data[0].salary;
    for (i = 1; i < N; i++) {
        if (data[i].salary < min_salary) {
            min_salary = data[i].salary;
        }
    }

    // Print results
    printf("Average salary: %.2f\n", avg_salary);
    printf("Maximum salary: %.2f\n", max_salary);
    printf("Minimum salary: %.2f\n", min_salary);

    // Generate random salaries for each employee
    for (i = 0; i < N; i++) {
        data[i].salary = (double)rand() / RAND_MAX * 10000 + 1000;
    }

    // Print updated salaries
    for (i = 0; i < N; i++) {
        printf("%d. %s (%.2f)\n", i + 1, data[i].name, data[i].salary);
    }

    return 0;
}