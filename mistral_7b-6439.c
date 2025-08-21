//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_RECORDS 100
#define MAX_FIELD 25
#define TABLE_NAME "Employees"
#define FIELD1 "Name"
#define FIELD2 "Age"
#define FIELD3 "Department"

typedef struct Record {
    char fields[MAX_FIELD][MAX_RECORDS];
} Record;

Record database[MAX_RECORDS];
int current_record = 0;

void print_message(char *message) {
    printf("\033[1;31m%s\033[0m", message);
}

void create_table() {
    print_message("Creating Table...");
    strcpy(database[0].fields[0], FIELD1);
    strcpy(database[0].fields[1], FIELD2);
    strcpy(database[0].fields[2], FIELD3);
    for (int i = 1; i < MAX_RECORDS; i++) {
        database[i].fields[0][0] = '\0';
        database[i].fields[1][0] = '\0';
        database[i].fields[2][0] = '\0';
    }
}

void insert_record(char name[], int age, char department[]) {
    if (current_record >= MAX_RECORDS) {
        print_message("Table is Full!");
        return;
    }
    strcpy(database[current_record].fields[0], name);
    itoa(age, database[current_record].fields[1], 10);
    strcpy(database[current_record].fields[2], department);
    current_record++;
}

void search_record(char *name) {
    int found = 0;
    for (int i = 0; i < current_record && !found; i++) {
        if (strcmp(database[i].fields[0], name) == 0) {
            print_message("Record Found!");
            printf("Age: %s\nDepartment: %s\n", database[i].fields[1], database[i].fields[2]);
            found = 1;
        }
    }
    if (!found)
        print_message("Record Not Found!");
}

void delete_record(char name[]) {
    int found = 0;
    int prev_record = -1;
    for (int i = 0; i < current_record && !found; i++) {
        if (strcmp(database[i].fields[0], name) == 0) {
            found = 1;
            if (prev_record == -1) {
                current_record--;
                memmove(database + current_record, database + i + 1, sizeof(Record) * (MAX_RECORDS - current_record));
            } else {
                memcpy(database + prev_record, database + i + 1, sizeof(Record) * (MAX_RECORDS - i));
            }
        } else {
            prev_record = i;
        }
    }
}

void itoa(int value, char *string, int base) {
    int i = 0;
    char digits[] = "0123456789ABCDEF";

    if (base < 2 || base > 36) {
        string[0] = '\0';
        return;
    }

    if (value < 0) {
        string[0] = '-';
        value *= -1;
    }

    while (value > 0) {
        string[i++] = digits[value % base];
        value /= base;
    }

    string[i] = '\0';

    // reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = string[j];
        string[j] = string[i - j - 1];
        string[i - j - 1] = temp;
    }
}

void main() {
    create_table();
    insert_record("John Doe", 25, "IT");
    insert_record("Jane Smith", 30, "HR");
    search_record("John Doe");
    delete_record("Jane Smith");
    search_record("Jane Smith");
}