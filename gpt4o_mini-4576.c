//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_LENGTH 256

typedef struct {
    int id;
    char name[MAX_LENGTH];
    int age;
    float salary;
} Employee;

typedef struct {
    Employee records[MAX_RECORDS];
    int size;
} EmployeeDatabase;

// Function prototypes
void load_data(EmployeeDatabase *db, const char *filename);
void add_employee(EmployeeDatabase *db, int id, const char *name, int age, float salary);
void print_database(const EmployeeDatabase *db);
void find_employees_above_salary(const EmployeeDatabase *db, float threshold);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <data_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    EmployeeDatabase db = { .size = 0 };
    
    load_data(&db, argv[1]);
    print_database(&db);
    
    float salary_threshold = 50000.0;
    printf("\nEmployees with salary above %.2f:\n", salary_threshold);
    find_employees_above_salary(&db, salary_threshold);

    // Add a new employee as an example
    add_employee(&db, 1001, "Alice Johnson", 28, 52000.0);
    printf("\nAfter adding a new employee:\n");
    print_database(&db);

    return EXIT_SUCCESS;
}

void load_data(EmployeeDatabase *db, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%d,%255[^,],%d,%f\n", 
                  &db->records[db->size].id, 
                  db->records[db->size].name, 
                  &db->records[db->size].age, 
                  &db->records[db->size].salary) == 4) {
        db->size++;
        if (db->size >= MAX_RECORDS) {
            fprintf(stderr, "Maximum records exceeded!\n");
            break;
        }
    }

    fclose(file);
}

void add_employee(EmployeeDatabase *db, int id, const char *name, int age, float salary) {
    if (db->size >= MAX_RECORDS) {
        fprintf(stderr, "Database is full! Cannot add more records.\n");
        return;
    }

    db->records[db->size].id = id;
    strncpy(db->records[db->size].name, name, MAX_LENGTH - 1);
    db->records[db->size].age = age;
    db->records[db->size].salary = salary;
    db->size++;
    printf("Added employee: ID=%d, Name=%s, Age=%d, Salary=%.2f\n", id, name, age, salary);
}

void print_database(const EmployeeDatabase *db) {
    printf("ID\tName\t\t\tAge\tSalary\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < db->size; i++) {
        printf("%d\t%-20s\t%d\t%.2f\n", 
               db->records[i].id, 
               db->records[i].name, 
               db->records[i].age, 
               db->records[i].salary);
    }
}

void find_employees_above_salary(const EmployeeDatabase *db, float threshold) {
    for (int i = 0; i < db->size; i++) {
        if (db->records[i].salary > threshold) {
            printf("ID=%d, Name=%s, Age=%d, Salary=%.2f\n", 
                   db->records[i].id, 
                   db->records[i].name, 
                   db->records[i].age, 
                   db->records[i].salary);
        }
    }
}