//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLUMNS 100
#define MAX_DATA 1000

typedef struct {
    char name[MAX_DATA];
    int age;
    float salary;
} Employee;

typedef struct {
    char name[MAX_DATA];
    int age;
    float salary;
} Customer;

typedef struct {
    int id;
    char name[MAX_DATA];
    int age;
    float salary;
} Record;

typedef struct {
    int num_records;
    Record records[MAX_ROWS];
} Table;

Table *create_table(int num_columns) {
    Table *table = malloc(sizeof(Table));
    table->num_records = 0;
    return table;
}

void add_record(Table *table, Record record) {
    table->records[table->num_records++] = record;
}

void print_table(Table *table) {
    printf("Table:\n");
    printf("+----+----------------+-----+----------------+\n");
    printf("| ID | Name            | Age | Salary          |\n");
    printf("+----+----------------+-----+----------------+\n");
    for (int i = 0; i < table->num_records; i++) {
        printf("| %d | %s            | %d | %.2f           |\n",
               table->records[i].id,
               table->records[i].name,
               table->records[i].age,
               table->records[i].salary);
    }
    printf("+----+----------------+-----+----------------+\n");
}

int main() {
    Table employees = *create_table(3);
    Table customers = *create_table(3);

    add_record(&employees, (Record){.id = 1,.name = "John",.age = 30,.salary = 50000});
    add_record(&employees, (Record){.id = 2,.name = "Jane",.age = 28,.salary = 60000});

    add_record(&customers, (Record){.id = 1,.name = "Alice",.age = 25,.salary = 0});
    add_record(&customers, (Record){.id = 2,.name = "Bob",.age = 35,.salary = 0});

    print_table(&employees);
    print_table(&customers);

    return 0;
}