//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *name;
    int age;
} Record;

void create_table(Record *table) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        table[i].name = (char *)malloc(20 * sizeof(char));
        table[i].age = 0;
    }
}

void insert_record(Record *table, char *name, int age) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (table[i].name == NULL) {
            table[i].name = (char *)malloc(20 * sizeof(char));
            strcpy(table[i].name, name);
            table[i].age = age;
            return;
        }
    }
    printf("Table is full.\n");
}

void delete_record(Record *table, char *name) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (strcmp(table[i].name, name) == 0) {
            free(table[i].name);
            table[i].name = NULL;
            table[i].age = 0;
            return;
        }
    }
}

void print_table(Record *table) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (table[i].name!= NULL) {
            printf("%s %d\n", table[i].name, table[i].age);
        }
    }
}

int main() {
    Record table[MAX_SIZE];
    create_table(table);
    insert_record(table, "John", 25);
    insert_record(table, "Mary", 30);
    print_table(table);
    delete_record(table, "John");
    print_table(table);
    return 0;
}