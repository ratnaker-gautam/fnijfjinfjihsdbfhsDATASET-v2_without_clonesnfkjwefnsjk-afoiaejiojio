//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
    int age;
    char gender[10];
    float salary;
} employee;

void create_database(employee *db, int n) {
    for (int i = 0; i < n; i++) {
        db[i].id = i + 1;
        sprintf(db[i].name, "Employee %d", i + 1);
        db[i].age = rand() % 50 + 21;
        db[i].gender[0] = rand() % 2? 'M' : 'F';
        db[i].gender[1] = 0;
        db[i].salary = rand() % 1000 * 100;
    }
}

void print_database(employee *db, int n) {
    for (int i = 0; i < n; i++) {
        printf("ID: %d\n", db[i].id);
        printf("Name: %s\n", db[i].name);
        printf("Age: %d\n", db[i].age);
        printf("Gender: %s\n", db[i].gender);
        printf("Salary: $%.2f\n\n", db[i].salary / 100);
    }
}

void sort_database(employee *db, int n, int (*compare)(const void *, const void *)) {
    qsort(db, n, sizeof(employee), compare);
}

int compare_age(const void *a, const void *b) {
    employee *e1 = (employee *)a;
    employee *e2 = (employee *)b;
    return e1->age - e2->age;
}

int compare_salary(const void *a, const void *b) {
    employee *e1 = (employee *)a;
    employee *e2 = (employee *)b;
    return e1->salary - e2->salary;
}

int main() {
    srand(time(NULL));
    employee db[100];
    int n = 10;
    create_database(db, n);
    print_database(db, n);
    sort_database(db, n, compare_age);
    printf("Sorted by Age:\n");
    print_database(db, n);
    sort_database(db, n, compare_salary);
    printf("\nSorted by Salary:\n");
    print_database(db, n);
    return 0;
}