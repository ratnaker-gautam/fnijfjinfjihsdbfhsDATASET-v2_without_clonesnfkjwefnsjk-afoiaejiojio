//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 1000
#define MAX_COLS 10

typedef struct {
    int id;
    char name[50];
    int age;
    float salary;
} Record;

Record database[MAX_ROWS][MAX_COLS];
int num_rows = 0;
int num_cols = 0;

void init_database() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            database[i][j].id = i * MAX_COLS + j;
            sprintf(database[i][j].name, "Name %d", i * MAX_COLS + j);
            database[i][j].age = rand() % 100;
            database[i][j].salary = rand() % 1000;
        }
    }
    num_rows = MAX_ROWS;
    num_cols = MAX_COLS;
}

void print_database() {
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            printf("%d\t%s\t%d\t%.2f\n", database[i][j].id, database[i][j].name, database[i][j].age, database[i][j].salary);
        }
    }
}

void sort_database(int (*compar)(const void *, const void *)) {
    qsort(database, num_rows, sizeof(Record), compar);
}

int compare_age(const void *a, const void *b) {
    return ((Record*)a)->age - ((Record*)b)->age;
}

int main() {
    init_database();
    print_database();
    sort_database(compare_age);
    print_database();
    return 0;
}